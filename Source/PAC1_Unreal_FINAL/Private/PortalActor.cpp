#include "PortalActor.h"

#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/TargetPoint.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UObject/ConstructorHelpers.h"

APortalActor::APortalActor()
{
    PrimaryActorTick.bCanEverTick = false;

    PortalRoot = CreateDefaultSubobject<USceneComponent>(TEXT("PortalRoot"));
    SetRootComponent(PortalRoot);

    PortalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortalMesh"));
    PortalMesh->SetupAttachment(PortalRoot);
    PortalMesh->SetRelativeLocation(FVector(0.0, 0.0, 130.0));
    PortalMesh->SetRelativeScale3D(FVector(0.1, 1.6, 2.6));
    PortalMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        PortalMesh->SetStaticMesh(CubeMesh.Object);
    }

    TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
    TriggerBox->SetupAttachment(PortalRoot);
    TriggerBox->SetRelativeLocation(FVector(0.0, 0.0, 130.0));
    TriggerBox->SetBoxExtent(FVector(35.0, 80.0, 130.0));
    TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
    TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    TriggerBox->SetGenerateOverlapEvents(true);
    TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &APortalActor::OnPortalOverlap);
}

void APortalActor::OnPortalOverlap(UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    ACharacter* Character = Cast<ACharacter>(OtherActor);
    if (!IsValid(Character) || !Character->IsPlayerControlled()
        || OtherComp != Character->GetCapsuleComponent() || bIsTeleporting)
    {
        return;
    }

    if (!IsValid(Destination))
    {
        UE_LOG(LogTemp, Warning, TEXT("%s: assign a Destination Target Point."), *GetName());
        return;
    }

    TGuardValue<bool> TeleportGuard(bIsTeleporting, true);
    const FVector DestinationLocation = Destination->GetActorLocation()
        + FVector(0.0, 0.0, Character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + 5.0);

    // Keep the player's facing direction and camera orientation.
    if (Character->TeleportTo(DestinationLocation, Character->GetActorRotation()))
    {
        Character->GetCharacterMovement()->StopMovementImmediately();
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("%s: destination is blocked."), *GetName());
    }
}
