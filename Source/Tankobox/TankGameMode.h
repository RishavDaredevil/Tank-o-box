// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TankGameMode.generated.h"

/**
 *
 */
UCLASS()
class TANKOBOX_API ATankGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATankGameMode();

	void ActorDied(AActor* DeadActor);

	// High Score Functions
	UFUNCTION(BlueprintCallable, Category = "High Scores")
	void AddAndSaveHighScore(const FString& PlayerName, int32 Score);

protected:
	virtual void BeginPlay() override;

private:
	void LoadHighScores();
	void SaveHighScores();

	class ATankPawn* PlayerTank;

	UPROPERTY()
	class UHighScoreSaveGame* HighScoreSaveGame;
};