#include "EnemyActor.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AEnemyActor::AEnemyActor()
{
    PrimaryActorTick.bCanEverTick = false;
    SetCanBeDamaged(true);

    EnemyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EnemyMesh"));
    SetRootComponent(EnemyMesh);
    EnemyMesh->SetMobility(EComponentMobility::Static);
    EnemyMesh->SetCollisionProfileName(TEXT("BlockAll"));
    EnemyMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    EnemyMesh->SetSimulatePhysics(false);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        EnemyMesh->SetStaticMesh(CubeMesh.Object);
    }
}

void AEnemyActor::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
}

float AEnemyActor::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    const float AppliedDamage = Super::TakeDamage(
        DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    if (AppliedDamage <= 0.0f || IsActorBeingDestroyed())
    {
        return 0.0f;
    }

    Health -= AppliedDamage;
    const FString Message = FString::Printf(
        TEXT("%s - Vida: %.0f / %.0f"), *GetName(), Health, MaxHealth);
    UE_LOG(LogTemp, Display, TEXT("%s"), *Message);
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, Message);
    }

    // L'enunciat demana que desaparegui quan la vida sigui menor que zero.
    if (Health < 0.0f)
    {
        Destroy();
    }

    return AppliedDamage;
}
