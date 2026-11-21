
#include "PlayerCharacter.h"

#include "CollisionQueryParams.h"
#include "EnhancedInputComponent.h"
#include "Engine/HitResult.h"
#include "Interfaces/Interactuable.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/GunComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"

APlayerCharacter::APlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    GunComponent = CreateDefaultSubobject<UGunComponent>(TEXT("GunComponent"));
    GunComponent->SetupAttachment(GetRootComponent());

    FireSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("FireSceneComponent"));
    FireSceneComponent->SetupAttachment(GunComponent);
    FireSceneComponent->SetRelativeLocation(FVector(100.0, 0.0, 60.0));

    bUseControllerRotationYaw = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate =
        FRotator(0.0f, 500.0f, 0.0f);
}

void APlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (APlayerController* PC =
        Cast<APlayerController>(GetController()))
    {
        if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
                LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            {
                if (DefaultMappingContext)
                {
                    Subsystem->AddMappingContext(
                        DefaultMappingContext, 0);
                }
            }
        }
    }
}

void APlayerCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void APlayerCharacter::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInput =
        Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveAction)
        {
            EnhancedInput->BindAction(
                MoveAction,
                ETriggerEvent::Triggered,
                this,
                &APlayerCharacter::Move);
        }

        if (LookAction)
        {
            EnhancedInput->BindAction(
                LookAction,
                ETriggerEvent::Triggered,
                this,
                &APlayerCharacter::Look);
        }

        if (JumpAction)
        {
            EnhancedInput->BindAction(
                JumpAction,
                ETriggerEvent::Started,
                this,
                &APlayerCharacter::Jump);

            EnhancedInput->BindAction(
                JumpAction,
                ETriggerEvent::Completed,
                this,
                &APlayerCharacter::StopJumping);
        }

        if (FireAction)
        {
            EnhancedInput->BindAction(
                FireAction,
                ETriggerEvent::Started,
                this,
                &APlayerCharacter::Fire);
        }

        if (InteractionAction)
        {
            EnhancedInput->BindAction(
                InteractionAction,
                ETriggerEvent::Started,
                this,
                &APlayerCharacter::Interact);
        }
    }
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
    const FVector2D MovementVector = Value.Get<FVector2D>();

    if (Controller)
    {
        const FRotator ControlRotation = Controller->GetControlRotation();
        const FRotator YawRotation(
            0.0f, ControlRotation.Yaw, 0.0f);

        const FVector ForwardDirection =
            FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

        const FVector RightDirection =
            FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        AddMovementInput(ForwardDirection, MovementVector.Y);
        AddMovementInput(RightDirection, MovementVector.X);
    }
}

void APlayerCharacter::Look(const FInputActionValue& Value)
{
    const FVector2D LookVector = Value.Get<FVector2D>();

    AddControllerYawInput(LookVector.X);
    AddControllerPitchInput(LookVector.Y);
}

void APlayerCharacter::Fire()
{
    // Conservem l'animació del braç
    if (FireMontage && GetMesh())
    {
        PlayAnimMontage(FireMontage);
    }

    GunComponent->Fire(FireSceneComponent);
}


void APlayerCharacter::Interact()
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    FVector StartLocation;
    FRotator ViewRotation;
    GetActorEyesViewPoint(StartLocation, ViewRotation);
    const FVector EndLocation = StartLocation + ViewRotation.Vector() * 200.0f;

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this);

    FHitResult HitResult;
    if (World->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation,
        ECC_Visibility, QueryParams))
    {
        AActor* HitActor = HitResult.GetActor();
        if (IsValid(HitActor) && HitActor->GetClass()->ImplementsInterface(
            UInteractuable::StaticClass()))
        {
            IInteractuable::Execute_Interact(HitActor, this);
        }
    }
}
