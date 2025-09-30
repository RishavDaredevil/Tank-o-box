// Copyright Epic Games, Inc. All Rights Reserved.

#include "RusherEnemy.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/DamageType.h"

ARusherEnemy::ARusherEnemy()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ARusherEnemy::BeginPlay()
{
	Super::BeginPlay();

	// Get a reference to the player pawn
	PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);

	// Bind the OnHit function to handle impact damage
	TankMesh->OnComponentHit.AddDynamic(this, &ARusherEnemy::OnHit);
}

void ARusherEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (PlayerPawn)
	{
		// Calculate the direction to the player
		FVector ToPlayer = PlayerPawn->GetActorLocation() - GetActorLocation();
		ToPlayer.Z = 0; // Constrain to XY plane
		ToPlayer.Normalize();

		// Apply force to move towards the player
		TankMesh->AddForce(ToPlayer * RushForce * DeltaTime, NAME_None, true);

        // Rotate to face the player
        FRotator TargetRotation = ToPlayer.Rotation();
        FRotator CurrentRotation = GetActorRotation();
        FRotator NewRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaTime, 2.0f);
        SetActorRotation(NewRotation);
	}
}

void ARusherEnemy::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	// Check if the hit actor is the player
	if (OtherActor && OtherActor == PlayerPawn)
	{
		// Apply impact damage
		UGameplayStatics::ApplyDamage(
			OtherActor,
			ImpactDamage,
			GetController(),
			this,
			UDamageType::StaticClass()
		);
	}
}