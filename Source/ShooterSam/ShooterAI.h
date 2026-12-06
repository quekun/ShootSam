// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "ShooterSamCharacter.h"
#include "Navigation/PathFollowingComponent.h"
#include "ShooterAI.generated.h"

/**
 * 
 */
UCLASS()
class SHOOTERSAM_API AShooterAI : public AAIController
{
	GENERATED_BODY()
public:

	virtual void Tick(float DeltaTime) override;
protected:
	// Called when the game starts
	virtual void BeginPlay() override;


public:


	FTimerHandle TimerHandle_MoveUpdate;

	UPROPERTY(EditAnywhere)
	float Radius = 200.f;

	UPROPERTY(EditAnywhere)
	UBehaviorTree* EnemyBehaviorTree;

	AShooterSamCharacter* PlayerPawn;
	AShooterSamCharacter* MyPawn;

	void StartBehaviorTree(AShooterSamCharacter* Player);
};
