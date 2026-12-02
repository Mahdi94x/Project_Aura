// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraComponent.h"
#include "Debuff_NiagaraComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECT_AURA_API UDebuff_NiagaraComponent : public UNiagaraComponent
{
	GENERATED_BODY()

public:
	UDebuff_NiagaraComponent();
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere)
	FGameplayTag DebuffTag;
	
protected:
	void DebuffTagChanged(const FGameplayTag CallbackTag, int32 NewCount);
	
	UFUNCTION()
	void OnOwnerDeath(AActor* DeadActor);

};
