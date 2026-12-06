// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#include "AbilitySystem/Abilities/Aura_SummonAbility.h"

TArray<FVector> UAura_SummonAbility::GetSpawnLocations()
{
	const FVector Forward = GetAvatarActorFromActorInfo()->GetActorForwardVector(); 
	const FVector Location = GetAvatarActorFromActorInfo()->GetActorLocation();
	
	const FVector LeftOfSpread = Forward.RotateAngleAxis(-SpawnSpreadAngle/2.f, FVector::UpVector); 
	const float DeltaSpread = SpawnSpreadAngle/NumOfMinions;
	
	TArray<FVector>	SpawnLocations;
	
	for (int32 i = 0; i < NumOfMinions; i++)
	{
		const FVector Direction = LeftOfSpread.RotateAngleAxis(DeltaSpread * i, FVector::UpVector); 
		FVector ChosenSpawnLocation = Location + Direction * FMath::RandRange(MinSpawnDistance, MaxSpawnDistance); 
		
		FHitResult Hit;
		GetWorld()->LineTraceSingleByChannel(Hit,
			ChosenSpawnLocation + FVector(0.f,0.f,400.f),
			ChosenSpawnLocation - FVector(0.f,0.f,400.f),
			ECC_Visibility);
		
		if (Hit.bBlockingHit)
		{
			ChosenSpawnLocation = Hit.ImpactPoint;
		}
		
		SpawnLocations.AddUnique(ChosenSpawnLocation);
	}
	
	return SpawnLocations;
}

TSubclassOf<APawn> UAura_SummonAbility::GetRandomMinionToSpawn()
{
	const int32 Selection = FMath::RandRange(0,MinionsClasses.Num()-1);
	return MinionsClasses[Selection];
}

