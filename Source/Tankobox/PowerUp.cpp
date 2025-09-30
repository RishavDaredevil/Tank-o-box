// Copyright Epic Games, Inc. All Rights Reserved.

#include "PowerUp.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TankPawn.h"

APowerUp::APowerUp()
{
	PrimaryActorTick.bCanEverTick = true;

	TriggerSphere = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerSphere"));
	RootComponent = TriggerSphere;
	TriggerSphere->SetSphereRadius(75.0f);
	TriggerSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	PowerUpMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PowerUpMesh"));
	PowerUpMesh->SetupAttachment(RootComponent);
	PowerUpMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APowerUp::BeginPlay()
{
	Super::BeginPlay();

	// Bind the overlap event
	TriggerSphere->OnComponentBeginOverlap.AddDynamic(this, &APowerUp::OnOverlapBegin);
}

void APowerUp::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ATankPawn* PlayerTank = Cast<ATankPawn>(OtherActor);
	if (PlayerTank)
	{
		ActivatePowerUp(PlayerTank);
		Destroy();
	}
}

void APowerUp::ActivatePowerUp(ATankPawn* PlayerTank)
{
	// Base implementation does nothing.
	// This function is meant to be overridden by child classes.
	UE_LOG(LogTemp, Warning, TEXT("Base APowerUp::ActivatePowerUp called. This should be overridden."));
}