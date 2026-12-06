// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShooterSamGameMode.h"
#include "ShooterSamCharacter.h"
#include "ShooterAI.h"
#include "Kismet/GameplayStatics.h"

AShooterSamGameMode::AShooterSamGameMode()
{
	// stub
}

void AShooterSamGameMode::BeginPlay()
{
	Super::BeginPlay();

	TArray<AActor*> EnemyAls;
	TArray<AActor*> Enemies;

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AShooterSamCharacter::StaticClass(), Enemies);
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AShooterAI::StaticClass(), EnemyAls);

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	EnemyCount = Enemies.Num();

	if (PlayerPawn)
	{
		Player = Cast<AShooterSamCharacter>(PlayerPawn);

		if (Player)
		{
			for (auto& LoopEnemyAl : EnemyAls)
			{
				AShooterAI* EnemyAl = Cast<AShooterAI>(LoopEnemyAl);
				if (EnemyAl)
				{
					EnemyAl->StartBehaviorTree(Player);
					UE_LOG(LogTemp, Display, TEXT("name is %s"), *EnemyAl->GetActorNameOrLabel());
				}
			}
		}
	}
}
