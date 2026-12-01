// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SelectorRoot.generated.h"


class USelectorEntry;

UCLASS(NotBlueprintType, EditInlineNew, DefaultToInstanced)
class USelectorRoot : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Instanced, NoClear, Category = "Selector", meta = (NoResetToDefault))
	TArray<TObjectPtr<USelectorEntry>> Entries;
};
