// Copyright Epic Games, Inc. All Rights Reserved.

#include "TankGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "TankPawn.h"
#include "EnemyTank.h"
#include "HighScoreSaveGame.h"

ATankGameMode::ATankGameMode()
{
	DefaultPawnClass = ATankPawn::StaticClass();
}

void ATankGameMode::BeginPlay()
{
	Super::BeginPlay();
	PlayerTank = Cast<ATankPawn>(UGameplayStatics::GetPlayerPawn(this, 0));
	LoadHighScores();
}

void ATankGameMode::ActorDied(AActor* DeadActor)
{
	if (DeadActor == PlayerTank)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Tank has died. Game Over."));
		// In a full game, you would get the player's name from a UI.
		// For now, we'll just save the score with a default name.
		// AddAndSaveHighScore("Player", PlayerTank->Score);
	}
	else if (AEnemyTank* DeadEnemy = Cast<AEnemyTank>(DeadActor))
	{
		if (PlayerTank)
		{
			PlayerTank->AddScore(DeadEnemy->GetScoreValue());
		}
		DeadEnemy->Destroy();
	}
}

void ATankGameMode::LoadHighScores()
{
	// Try to load an existing save game
	if (UGameplayStatics::DoesSaveGameExist(TEXT("HighScores"), 0))
	{
		HighScoreSaveGame = Cast<UHighScoreSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("HighScores"), 0));
	}
	else
	{
		// If none exists, create a new one
		HighScoreSaveGame = Cast<UHighScoreSaveGame>(UGameplayStatics::CreateSaveGameObject(UHighScoreSaveGame::StaticClass()));
	}
}

void ATankGameMode::SaveHighScores()
{
	if (HighScoreSaveGame)
	{
		UGameplayStatics::SaveGameToSlot(HighScoreSaveGame, TEXT("HighScores"), 0);
	}
}

void ATankGameMode::AddAndSaveHighScore(const FString& PlayerName, int32 Score)
{
	if (HighScoreSaveGame)
	{
		FHighScoreEntry NewEntry;
		NewEntry.PlayerName = PlayerName;
		NewEntry.Score = Score;

		HighScoreSaveGame->HighScores.Add(NewEntry);
		// Sort the scores in descending order
		HighScoreSaveGame->HighScores.Sort();

		// Optional: Trim the list to a Top 10
		if (HighScoreSaveGame->HighScores.Num() > 10)
		{
			HighScoreSaveGame->HighScores.RemoveAt(10, HighScoreSaveGame->HighScores.Num() - 10, true);
		}

		SaveHighScores();
	}
}