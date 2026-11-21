// Fill out your copyright notice in the Description page of Project Settings.

#include "DoorActor.h"

#include "Components/SceneComponent.h"

ADoorActor::ADoorActor()
{
    PrimaryActorTick.bCanEverTick = false;

    USceneComponent* DoorRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DoorRoot"));
    SetRootComponent(DoorRoot);
    DoorRoot->SetMobility(EComponentMobility::Movable);
}

void ADoorActor::Interact_Implementation(AActor* Interactor)
{
    OpenCloseDoor();
}

void ADoorActor::OpenCloseDoor()
{
    const FVector Offset = bIsDoorOpen ? DoorMovementOffset : -DoorMovementOffset;
    if (SetActorLocation(GetActorLocation() + Offset))
    {
        bIsDoorOpen = !bIsDoorOpen;
    }
}
