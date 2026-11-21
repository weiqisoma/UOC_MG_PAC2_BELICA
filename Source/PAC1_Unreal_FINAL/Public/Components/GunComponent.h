#pragma once

#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "GunComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PAC1_UNREAL_FINAL_API UGunComponent : public UStaticMeshComponent
{
    GENERATED_BODY()

public:
    UGunComponent();
    void Fire(USceneComponent* FirePosComponent);

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Settings",
        meta = (ClampMin = "1.0", Units = "cm"))
    float Distance = 1000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Settings",
        meta = (ClampMin = "0.0"))
    float Damage = 40.0f;
};
