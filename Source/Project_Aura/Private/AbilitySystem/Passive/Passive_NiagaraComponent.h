// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraComponent.h"
#include "GameplayTagContainer.h"
#include "Passive_NiagaraComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECT_AURA_API UPassive_NiagaraComponent : public UNiagaraComponent
{
	GENERATED_BODY()

public:
	
	UPassive_NiagaraComponent();
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly)
	FGameplayTag PassiveSpellTag;
	
protected:
	
	void OnPassiveActivate(const FGameplayTag& AssetTag, bool bActivate);
};
