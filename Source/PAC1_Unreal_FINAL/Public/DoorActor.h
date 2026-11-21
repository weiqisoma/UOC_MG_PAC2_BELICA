// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interactuable.h"
#include "DoorActor.generated.h"

UCLASS()
class PAC1_UNREAL_FINAL_API ADoorActor : public AActor, public IInteractuable
{
    GENERATED_BODY()

public:
    ADoorActor();

    virtual void Interact_Implementation(AActor* Interactor) override;

protected:
    UPROPERTY(EditAnywhere, Category = "Settings")
    FVector DoorMovementOffset = FVector(0.0, 0.0, -250.0);

private:
    bool bIsDoorOpen = false;

    void OpenCloseDoor();
};
