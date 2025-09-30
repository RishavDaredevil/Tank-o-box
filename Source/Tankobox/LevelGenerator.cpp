// Copyright Epic Games, Inc. All Rights Reserved.

#include "LevelGenerator.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"

ALevelGenerator::ALevelGenerator()
{
	PrimaryActorTick.bCanEverTick = false;

	// For convenience, let's find the default cube mesh to use for the walls.
	// This avoids needing to set it manually in the editor for this basic setup.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMeshAsset(TEXT("/Engine/BasicShapes/Cube"));
	if (CubeMeshAsset.Succeeded())
	{
		WallMesh = CubeMeshAsset.Object;
	}
}

void ALevelGenerator::BeginPlay()
{
	Super::BeginPlay();
	GenerateLevel();
}

void ALevelGenerator::GenerateLevel()
{
	if (!WallMesh)
	{
		UE_LOG(LogTemp, Error, TEXT("WallMesh is not set in ALevelGenerator."));
		return;
	}

	const FVector Origin = GetActorLocation();
	const float WallHeight = 200.0f; // Give the walls some height

	for (int32 Row = 0; Row < LevelLayout.Num(); ++Row)
	{
		for (int32 Col = 0; Col < LevelLayout[Row].Len(); ++Col)
		{
			if (LevelLayout[Row][Col] == 'X')
			{
				const float XPos = Origin.X + Col * CellSize;
				const float YPos = Origin.Y + Row * CellSize;
				const FVector SpawnLocation(XPos, YPos, Origin.Z + WallHeight / 2.0f);
				const FRotator SpawnRotation = FRotator::ZeroRotator;

				FActorSpawnParameters SpawnParams;
				SpawnParams.Owner = this;
				AStaticMeshActor* Wall = GetWorld()->SpawnActor<AStaticMeshActor>(SpawnLocation, SpawnRotation, SpawnParams);

				if (Wall)
				{
					Wall->GetStaticMeshComponent()->SetStaticMesh(WallMesh);
					Wall->GetStaticMeshComponent()->SetMobility(EComponentMobility::Static);
					Wall->SetActorScale3D(FVector(CellSize / 100.f, CellSize / 100.f, WallHeight / 100.f));
				}
			}
		}
	}
}