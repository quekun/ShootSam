// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_PlayerLocationIfSeen.h"
#include "ShooterAI.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "ShooterSamCharacter.h"

UBTService_PlayerLocationIfSeen::UBTService_PlayerLocationIfSeen()
{
	NodeName = TEXT("Update PlayerLocation If Seen");
}

void UBTService_PlayerLocationIfSeen::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	AShooterAI* OwnerController = Cast<AShooterAI>(OwnerComp.GetAIOwner());
	if (OwnerController)
	{
		AShooterSamCharacter* Player = Cast<AShooterSamCharacter>(OwnerController->PlayerPawn);
		UBlackboardComponent* BlackboardComp = OwnerController->GetBlackboardComponent();
		if (Player && BlackboardComp)
		{
			if (OwnerController->LineOfSightTo(Player))
			{
				BlackboardComp->SetValueAsVector(PlayerLocationKey.SelectedKeyName, Player->GetActorLocation());
				BlackboardComp->SetValueAsVector(LastKnownPlayerLocationKey.SelectedKeyName, Player->GetActorLocation());
				OwnerController->SetFocus(Player);
			}
			else
			{
				BlackboardComp->ClearValue(PlayerLocationKey.SelectedKeyName);
				OwnerController->ClearFocus(EAIFocusPriority::Gameplay);
			}
		}
	}

}

