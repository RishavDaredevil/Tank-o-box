// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpreadShotPowerUp.h"
#include "TankPawn.h"

void ASpreadShotPowerUp::ActivatePowerUp(ATankPawn* PlayerTank)
{
	// Call the public method on the tank to activate the effect
	if (PlayerTank)
	{
		PlayerTank->ActivateSpreadShot(Duration);
	}
}