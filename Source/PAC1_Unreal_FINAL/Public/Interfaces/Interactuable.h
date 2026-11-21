// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactuable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UInteractuable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class PAC1_UNREAL_FINAL_API IInteractuable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintNativeEvent)
	void Interact(AActor* Interactor);
};