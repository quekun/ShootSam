# ShootSam
核心展示技术点：骨骼隐藏、武器插槽挂载与视点准星瞄准

```cpp

----------------ShooterSamCharacter.cpp---------------------

void AShooterSamCharacter::BeginPlay()
{
  	.......
	Gun = GetWorld()->SpawnActor<AGun>(GunClass);
	GetMesh()->HideBoneByName("weapon_r", EPhysBodyOp::PBO_None);
	if (Gun)
	{
		Gun->PlayerController = GetController();
		Gun->SetOwner(this);
		Gun->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepRelativeTransform,TEXT("WeaponSocket"));
	}
  	........
}

-------------------------------------------------------------

-------------------------Gun.cpp-----------------------------

void AGun::PullTrigger()
{
  	............
	FVector ViewPointLocation;
	FRotator ViewPointRotation;
	PlayerController->GetPlayerViewPoint(ViewPointLocation, ViewPointRotation);
	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(GetOwner());
	bool IsHit=GetWorld()->LineTraceSingleByChannel(HitResult, ViewPointLocation,
	ViewPointLocation + ViewPointRotation.Vector() * MaxRange,ECC_GameTraceChannel2,Params);
  	............
}

------------------------------------------------------------

```
