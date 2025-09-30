// Copyright Epic Games, Inc. All Rights Reserved.

#include "EnemyTank.h"
#include "Components/StaticMeshComponent.h"
#include "HealthComponent.h"

AEnemyTank::AEnemyTank()
{
	PrimaryActorTick.bCanEverTick = true;

	TankMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TankMesh"));
	RootComponent = TankMesh;

	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
}

void AEnemyTank::BeginPlay()
{
	Super::BeginPlay();

	// Enable physics simulation, which is essential for the AI movement.
	TankMesh->SetSimulatePhysics(true);
}

void AEnemyTank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}