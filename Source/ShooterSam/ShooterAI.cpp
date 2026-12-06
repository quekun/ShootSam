// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterAI.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"
#include "BehaviorTree/BlackboardComponent.h"

void AShooterAI::BeginPlay()
{
	Super::BeginPlay();
}


void AShooterAI::StartBehaviorTree(AShooterSamCharacter* Player)
{

	if (EnemyBehaviorTree)
	{
		MyPawn = Cast<AShooterSamCharacter>(GetPawn());
		if (Player)
		{
			PlayerPawn = Player;
		}
		RunBehaviorTree(EnemyBehaviorTree);
		
		UBlackboardComponent* BlackboardComponent = GetBlackboardComponent();
		if (BlackboardComponent && Player && MyPawn)
		{
			BlackboardComponent->SetValueAsVector("PlayerLocation", Player->GetActorLocation());
			BlackboardComponent->SetValueAsVector("StartLocation", MyPawn->GetActorLocation());
		}
	}

}

void AShooterAI::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}