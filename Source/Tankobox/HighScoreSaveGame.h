// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "HighScoreSaveGame.generated.h"

USTRUCT(BlueprintType)
struct FHighScoreEntry
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, Category = "High Score")
	FString PlayerName;

	UPROPERTY(VisibleAnywhere, Category = "High Score")
	int32 Score;

	// Overload the '<' operator to allow sorting
	bool operator<(const FHighScoreEntry& Other) const
	{
		return Score > Other.Score; // Sort descending
	}
};

UCLASS()
class TANKOBOX_API UHighScoreSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Category = "High Scores")
	TArray<FHighScoreEntry> HighScores;

	UPROPERTY(VisibleAnywhere, Category = "Save Game")
	FString SaveSlotName;

	UPROPERTY(VisibleAnywhere, Category = "Save Game")
	uint32 UserIndex;

	UHighScoreSaveGame();
};