// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskNode_Fire.h"
#include "ShooterSamCharacter.h"
#include "ShooterAI.h"

UBTTaskNode_Fire::UBTTaskNode_Fire()
{
	NodeName = TEXT("Fire At Player");
}

EBTNodeResult::Type UBTTaskNode_Fire::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);
	AShooterAI* OwnerController = Cast<AShooterAI>(OwnerComp.GetAIOwner());
	if (OwnerController)
	{
		AShooterSamCharacter* Player = OwnerController->PlayerPawn;
		AShooterSamCharacter* Enemy = OwnerController->MyPawn;
		if (Player && Enemy && Player->IsAlive)
		{
			Enemy->Fire();
			return EBTNodeResult::Succeeded;
		}
	}
	return EBTNodeResult::Failed;
}
