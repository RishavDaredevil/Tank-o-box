// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "EnemyTank.h"
#include "GruntEnemy.generated.h"

class AProjectile;

UCLASS()
class TANKOBOX_API AGruntEnemy : public AEnemyTank
{
	GENERATED_BODY()

public:
	AGruntEnemy();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	void Fire();
	void Move();

	// Projectile class to spawn
	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<AProjectile> ProjectileClass;

	// Timer handle for firing
	FTimerHandle FireRateTimerHandle;
	float FireRate = 2.0f;

	// Timer handle for changing direction
	FTimerHandle MoveTimerHandle;
	float MoveRate = 1.5f;

	// Movement properties
	UPROPERTY(EditAnywhere, Category = "Movement")
	float MoveForce = 200000.f;

	// Firing properties
	UPROPERTY(EditAnywhere, Category = "Combat")
	float FireImpulseStrength = 300000.f;
};