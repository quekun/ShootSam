// Fill out your copyright notice in the Description page of Project Settings.


#include "Gun.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AGun::AGun()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalMesh->SetupAttachment(RootComponent);

	MuzzleFlashParticleSystem= CreateDefaultSubobject<UNiagaraComponent>(TEXT("MuzzleFlashParticleSystem"));
	MuzzleFlashParticleSystem->SetupAttachment(SkeletalMesh);
}

// Called when the game starts or when spawned
void AGun::BeginPlay()
{
	Super::BeginPlay();
	MuzzleFlashParticleSystem->Deactivate();
}

// Called every frame
void AGun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGun::PullTrigger()
{
	MuzzleFlashParticleSystem->Activate(true);
	FVector ViewPointLocation;
	FRotator ViewPointRotation;
	PlayerController->GetPlayerViewPoint(ViewPointLocation, ViewPointRotation);
	
	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(GetOwner());
	bool IsHit=GetWorld()->LineTraceSingleByChannel(HitResult, ViewPointLocation,
		ViewPointLocation + ViewPointRotation.Vector() * MaxRange,ECC_GameTraceChannel2,Params);

	if (ShootSound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), ShootSound, GetActorLocation());
	}
	if (IsHit)
	{
		UGameplayStatics::ApplyDamage(HitResult.GetActor(),BulletDamage,
			PlayerController,this,UDamageType::StaticClass());

		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			ImpactParticleSystem,
			HitResult.ImpactPoint,        
			HitResult.ImpactPoint.Rotation()
		);
		if (ImpactSound)
		{
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), ImpactSound, HitResult.ImpactPoint);
		}
	}
	
}

