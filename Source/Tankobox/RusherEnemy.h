// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "EnemyTank.h"
#include "RusherEnemy.generated.h"

UCLASS()
class TANKOBOX_API ARusherEnemy : public AEnemyTank
{
	GENERATED_BODY()

public:
	ARusherEnemy();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

public:
	virtual void Tick(float DeltaTime) override;

private:
	// The force applied to move towards the player
	UPROPERTY(EditAnywhere, Category = "Movement")
	float RushForce = 400000.f;

	// The damage dealt on impact
	UPROPERTY(EditAnywhere, Category = "Combat")
	float ImpactDamage = 40.f;

	// A reference to the player pawn
	TObjectPtr<APawn> PlayerPawn;
};