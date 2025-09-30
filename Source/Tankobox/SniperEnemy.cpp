// Copyright Epic Games, Inc. All Rights Reserved.

#include "SniperEnemy.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "Projectile.h"

ASniperEnemy::ASniperEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	// Create the turret mesh and attach it to the tank's body
	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TurretMesh"));
	TurretMesh->SetupAttachment(TankMesh);
}

void ASniperEnemy::BeginPlay()
{
	Super::BeginPlay();

	// The sniper is stationary, so we disable physics on its body.
	// This overrides the behavior from the AEnemyTank base class.
	TankMesh->SetSimulatePhysics(false);

	// Get a reference to the player
	PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);

	// Set a repeating timer to fire projectiles
	GetWorldTimerManager().SetTimer(FireRateTimerHandle, this, &ASniperEnemy::Fire, FireRate, true, 1.0f);
}

void ASniperEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Continuously track the player
	TrackPlayer();
}

void ASniperEnemy::TrackPlayer()
{
	if (PlayerPawn && TurretMesh)
	{
		// Calculate the direction to the player
		const FVector ToPlayer = PlayerPawn->GetActorLocation() - TurretMesh->GetComponentLocation();
		const FRotator TargetRotation = FRotator(0.f, ToPlayer.Rotation().Yaw, 0.f);

		// Smoothly rotate the turret to face the player
		TurretMesh->SetWorldRotation(FMath::RInterpTo(
			TurretMesh->GetComponentRotation(),
			TargetRotation,
			GetWorld()->GetDeltaSeconds(),
			5.0f // Turret turn speed
		));
	}
}

void ASniperEnemy::Fire()
{
	if (ProjectileClass && PlayerPawn)
	{
		const FVector SpawnLocation = TurretMesh->GetComponentLocation() + TurretMesh->GetForwardVector() * 150.f;
		const FRotator SpawnRotation = TurretMesh->GetComponentRotation();

		AProjectile* TempProjectile = GetWorld()->SpawnActor<AProjectile>(ProjectileClass, SpawnLocation, SpawnRotation);
		if (TempProjectile)
		{
			const FVector Impulse = TurretMesh->GetForwardVector() * FireImpulseStrength;
			TempProjectile->FindComponentByClass<UStaticMeshComponent>()->AddImpulse(Impulse, NAME_None, true);
			TempProjectile->SetLifeSpan(4.0f); // Longer lifespan for high-velocity shot
		}
	}
}