// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RogueGarbageCollectorSubsystem.generated.h"

/**
 * Managing the Garbage Collection State like pause/resume during COMBAT, BOSS fights etc. to avoid further pressure on GameThread when we expect it to be bottlenecked with gameplay logic.
 * See DefaultEngine.ini for several gc.* configs related to pause/resume. NOTE: Pause/Resume was introduced in UE 5.8.
 */
UCLASS()
class ACTIONROGUELIKE_API URogueGarbageCollectorSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
	
	
protected:
	
	virtual void CheckIsGCAllowed();
	
	FTimerHandle CheckGCStatus_TimerHandle;
	
};
