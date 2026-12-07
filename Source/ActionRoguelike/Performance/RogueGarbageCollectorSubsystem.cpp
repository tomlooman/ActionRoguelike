// Fill out your copyright notice in the Description page of Project Settings.


#include "RogueGarbageCollectorSubsystem.h"

#include "AI/RogueAICharacter.h"
#include "Core/RogueGameInstance.h"


void URogueGarbageCollectorSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// Low interval should be sufficient
	const float Interval = 0.1f;
	GetWorld()->GetTimerManager().SetTimer(CheckGCStatus_TimerHandle, this, &ThisClass::CheckIsGCAllowed, Interval, true);
}


void URogueGarbageCollectorSubsystem::CheckIsGCAllowed()
{
	URogueGameInstance* GI = CastChecked<URogueGameInstance>(GetGameInstance());
	
	// Design Note
	// - We assume ANY enemy with a target sets the whole world into a "Combat" state, that's not neccessarily useful enough as we may still be in some kind of 'downtime' depending on the game design
	// - we may just look for a TAG in the world state, or on players, or any PAWN instead of looking for having a valid attack target.

	bool bAnyMonsterInCombat = false;
	// Ideally we check against a TAG rather than a specific object's enemy target
	for (TWeakObjectPtr<APawn> AliveMonster : GI->AliveMonsters)
	{	
		ARogueAICharacter* EnemyMonster = Cast<ARogueAICharacter>(AliveMonster.Get());
		// @todo: target actor is fetched via AIController that dont exist on clients, we should probably swap to something replicated like a 'InCombat' gameplay tag on the Pawn
		if (EnemyMonster && IsValid(EnemyMonster->GetTargetActor()))
		{
			bAnyMonsterInCombat = true;
			break;
		}
	}
	
	if (bAnyMonsterInCombat)
	{
		GEngine->PauseGarbageCollection();
	}
	else
	{
		GEngine->ResumeGarbageCollection();
	}
}
