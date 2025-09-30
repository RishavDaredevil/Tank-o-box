// Copyright Epic Games, Inc. All Rights Reserved.

#include "TankPawn.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/StaticMesh.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Projectile.h"
#include "HealthComponent.h"

ATankPawn::ATankPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	TankMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TankMesh"));
	RootComponent = TankMesh;

	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
}

void ATankPawn::BeginPlay()
{
	Super::BeginPlay();

	TankMesh->SetSimulatePhysics(true);

	// Set up Enhanced Input
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(TankMappingContext, 0);
		}
	}
}

void ATankPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ATankPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Bind input actions
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATankPawn::HandleMove);
		EnhancedInputComponent->BindAction(TurnAction, ETriggerEvent::Triggered, this, &ATankPawn::HandleTurn);
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &ATankPawn::Fire);
	}
}

void ATankPawn::HandleMove(const FInputActionValue& Value)
{
	const float MoveDirection = Value.Get<float>();
	if (MoveDirection != 0.f)
	{
		const FVector Force = GetActorForwardVector() * MoveDirection * MoveSpeed * GetWorld()->GetDeltaSeconds();
		TankMesh->AddForce(Force, NAME_None, true);
	}
}

void ATankPawn::HandleTurn(const FInputActionValue& Value)
{
	const float TurnDirection = Value.Get<float>();
	if (TurnDirection != 0.f)
	{
		const FVector Torque = FVector(0.f, 0.f, TurnDirection * TurnSpeed * GetWorld()->GetDeltaSeconds());
		TankMesh->AddTorqueInRadians(Torque, NAME_None, true);
	}
}

void ATankPawn::Fire()
{
	if (!ProjectileClass)
	{
		return;
	}

	const FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * 150.f;
	const FRotator SpawnRotation = GetActorRotation();

	auto SpawnAndFireProjectile = [&](const FRotator& Rotation)
	{
		AProjectile* TempProjectile = GetWorld()->SpawnActor<AProjectile>(ProjectileClass, SpawnLocation, Rotation);
		if (TempProjectile)
		{
			const FVector Impulse = Rotation.Vector() * FireImpulseStrength;
			TempProjectile->FindComponentByClass<UStaticMeshComponent>()->AddImpulse(Impulse, NAME_None, true);
			TempProjectile->SetLifeSpan(3.0f);
		}
	};

	// Fire the center projectile
	SpawnAndFireProjectile(SpawnRotation);

	// If spread shot is active, fire two more projectiles at an angle
	if (bIsSpreadShotActive)
	{
		const float SpreadAngle = 15.f;
		SpawnAndFireProjectile(SpawnRotation + FRotator(0, -SpreadAngle, 0));
		SpawnAndFireProjectile(SpawnRotation + FRotator(0, SpreadAngle, 0));
	}
}

void ATankPawn::ActivateSpreadShot(float Duration)
{
	bIsSpreadShotActive = true;
	// Set a timer to deactivate the effect after the duration
	GetWorldTimerManager().SetTimer(SpreadShotTimerHandle, this, &ATankPawn::DeactivateSpreadShot, Duration, false);
}

void ATankPawn::DeactivateSpreadShot()
{
	bIsSpreadShotActive = false;
}

void ATankPawn::AddScore(int32 Amount)
{
	Score += Amount;
}