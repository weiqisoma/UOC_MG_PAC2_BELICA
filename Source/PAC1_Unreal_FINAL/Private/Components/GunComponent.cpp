#include "Components/GunComponent.h"

#include "CollisionQueryParams.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "Engine/HitResult.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/DamageType.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

UGunComponent::UGunComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void UGunComponent::Fire(USceneComponent* FirePosComponent)
{
    UWorld* World = GetWorld();
    if (!World || !IsValid(FirePosComponent))
    {
        return;
    }

    const FVector StartPos = FirePosComponent->GetComponentLocation();
    const FVector EndPos = StartPos + FirePosComponent->GetForwardVector() * Distance;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(GetOwner());

    FHitResult Hit;
    const bool bHit = World->LineTraceSingleByChannel(
        Hit, StartPos, EndPos, ECC_Visibility, QueryParams);

    DrawDebugLine(World, StartPos, EndPos, FColor::Red, false, 1.0f);

    if (bHit && IsValid(Hit.GetActor()))
    {
        DrawDebugPoint(World, Hit.ImpactPoint, 16.0f, FColor::Orange, false, 1.0f);
        const FString Message = FString::Printf(
            TEXT("Hitting Actor: %s, Impact Point: %s, Impact Normal: %s"),
            *Hit.GetActor()->GetName(),
            *Hit.ImpactPoint.ToString(),
            *Hit.ImpactNormal.ToString());
        UE_LOG(LogTemp, Display, TEXT("%s"), *Message);
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(33, 3.0f, FColor::Orange, Message);
        }

        const APawn* Shooter = Cast<APawn>(GetOwner());
        UGameplayStatics::ApplyPointDamage(
            Hit.GetActor(),
            Damage,
            FirePosComponent->GetForwardVector(),
            Hit,
            Shooter ? Shooter->GetController() : nullptr,
            GetOwner(),
            UDamageType::StaticClass());
    }
}
