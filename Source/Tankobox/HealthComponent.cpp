// Copyright Epic Games, Inc. All Rights Reserved.

#include "HealthComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TankGameMode.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;
	GameMode = Cast<ATankGameMode>(UGameplayStatics::GetGameMode(this));

	// Bind the TakeDamage function to the owner's OnTakeAnyDamage delegate
	GetOwner()->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::TakeDamage);
}

void UHealthComponent::TakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	if (Damage <= 0.f)
	{
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - Damage, 0.f, MaxHealth);
	UE_LOG(LogTemp, Warning, TEXT("%s Current Health: %f"), *GetOwner()->GetName(), CurrentHealth);

	if (CurrentHealth <= 0.f && GameMode)
	{
		GameMode->ActorDied(DamagedActor);
	}
}