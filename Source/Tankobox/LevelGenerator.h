// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LevelGenerator.generated.h"

UCLASS()
class TANKOBOX_API ALevelGenerator : public AActor
{
	GENERATED_BODY()

public:
	ALevelGenerator();

protected:
	virtual void BeginPlay() override;

private:
	// The static mesh to use for the walls
	UPROPERTY(EditDefaultsOnly, Category = "Level")
	UStaticMesh* WallMesh;

	// The size of each grid cell
	UPROPERTY(EditAnywhere, Category = "Level")
	float CellSize = 200.f;

	// The 2D array defining the level layout. 'X' represents a wall.
	TArray<FString> LevelLayout = {
		"XXXXXXXXXXXXXXXXXXXX",
		"X        XX        X",
		"X XX XXXX XX XXXX XX",
		"X XX XXXX XX XXXX XX",
		"X                  X",
		"X XX XXXXXXXX XX X",
		"X XX X      X XX X",
		"X    X XXXX X    X",
		"XXXXXX X  X XXXXXXX",
		"XXXXXX X  X XXXXXXX",
		"X    X XXXX X    X",
		"X XX X      X XX X",
		"X XX XXXXXXXX XX X",
		"X                  X",
		"X XX XXXX XX XXXX XX",
		"X XX XXXX XX XXXX XX",
		"X        XX        X",
		"XXXXXXXXXXXXXXXXXXXX"
	};

	void GenerateLevel();
};