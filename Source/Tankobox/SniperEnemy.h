// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "EnemyTank.h"
#include "SniperEnemy.generated.h"

class AProjectile;

UCLASS()
class TANKOBOX_API ASniperEnemy : public AEnemyTank
{
	GENERATED_BODY()

public:
	ASniperEnemy();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	void Fire();
	void TrackPlayer();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* TurretMesh;

	// Projectile class to spawn
	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<AProjectile> ProjectileClass;

	// Timer handle for firing
	FTimerHandle FireRateTimerHandle;
	float FireRate = 3.0f;

	// Firing properties
	UPROPERTY(EditAnywhere, Category = "Combat")
	float FireImpulseStrength = 800000.f; // Higher velocity for sniper

	// A reference to the player pawn
	TObjectPtr<APawn> PlayerPawn;
};