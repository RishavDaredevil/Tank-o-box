// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "PowerUp.h"
#include "SpreadShotPowerUp.generated.h"

/**
 *
 */
UCLASS()
class TANKOBOX_API ASpreadShotPowerUp : public APowerUp
{
	GENERATED_BODY()

protected:
	// Overrides the base class function to implement the spread shot effect
	virtual void ActivatePowerUp(class ATankPawn* PlayerTank) override;

private:
	// How long the spread shot effect lasts in seconds
	UPROPERTY(EditAnywhere, Category = "PowerUp")
	float Duration = 10.0f;
};