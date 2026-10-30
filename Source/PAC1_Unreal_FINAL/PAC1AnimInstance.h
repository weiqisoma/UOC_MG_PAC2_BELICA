
#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "PAC1AnimInstance.generated.h"

UCLASS()
class PAC1_UNREAL_FINAL_API UPAC1AnimInstance : public UAnimInstance
{
    GENERATED_BODY()

public:

    virtual void NativeUpdateAnimation(float DeltaSeconds) override;

    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    float GroundSpeed = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    bool bShouldMove = false;

    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    bool bIsFalling = false;
};
