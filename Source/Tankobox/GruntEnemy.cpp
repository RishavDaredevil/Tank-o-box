// Copyright Epic Games, Inc. All Rights Reserved.

#include "GruntEnemy.h"
#include "Projectile.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/KismetMathLibrary.h"

AGruntEnemy::AGruntEnemy()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGruntEnemy::BeginPlay()
{
	Super::BeginPlay();

	// Set a repeating timer to fire projectiles
	GetWorldTimerManager().SetTimer(FireRateTimerHandle, this, &AGruntEnemy::Fire, FireRate, true, FMath::RandRange(0.5f, 2.0f));

	// Set a repeating timer to change movement direction
	GetWorldTimerManager().SetTimer(MoveTimerHandle, this, &AGruntEnemy::Move, MoveRate, true, 0.f);
}

void AGruntEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AGruntEnemy::Fire()
{
	if (ProjectileClass)
	{
		const FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * 150.f;
		const FRotator SpawnRotation = GetActorRotation();

		AProjectile* TempProjectile = GetWorld()->SpawnActor<AProjectile>(ProjectileClass, SpawnLocation, SpawnRotation);
		if (TempProjectile)
		{
			const FVector Impulse = GetActorForwardVector() * FireImpulseStrength;
			TempProjectile->FindComponentByClass<UStaticMeshComponent>()->AddImpulse(Impulse, NAME_None, true);
			TempProjectile->SetLifeSpan(3.0f);
		}
	}
}

void AGruntEnemy::Move()
{
    // Generate a random direction on the XY plane
    const float RandomYaw = FMath::RandRange(-180.f, 180.f);
    const FRotator RandomRotation = FRotator(0.f, RandomYaw, 0.f);
    const FVector RandomDirection = RandomRotation.Vector();

    // Apply a force in the new random direction
    TankMesh->AddForce(RandomDirection * MoveForce, NAME_None, true);

    // Also apply a random torque to make it spin a bit
    const float RandomTorque = FMath::RandRange(-1.f, 1.f) * MoveForce * 0.5f;
    TankMesh->AddTorqueInRadians(FVector(0.f, 0.f, RandomTorque), NAME_None, true);
}