#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemyActor.generated.h"

class UStaticMeshComponent;

UCLASS()
class PAC1_UNREAL_FINAL_API AEnemyActor : public AActor
{
    GENERATED_BODY()

public:
    AEnemyActor();

    virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy")
    TObjectPtr<UStaticMeshComponent> EnemyMesh;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy",
        meta = (ClampMin = "1.0"))
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Enemy")
    float Health = 100.0f;
};
