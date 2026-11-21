#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PortalActor.generated.h"

class ATargetPoint;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class PAC1_UNREAL_FINAL_API APortalActor : public AActor
{
    GENERATED_BODY()

public:
    APortalActor();

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal")
    TObjectPtr<USceneComponent> PortalRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal")
    TObjectPtr<UStaticMeshComponent> PortalMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal")
    TObjectPtr<UBoxComponent> TriggerBox;

    // Place this Target Point on the destination floor.
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Portal")
    TObjectPtr<ATargetPoint> Destination;

private:
    bool bIsTeleporting = false;

    UFUNCTION()
    void OnPortalOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);
};
