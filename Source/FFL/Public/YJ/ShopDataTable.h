// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ShopDataTable.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FShopItemeRow : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()


public:
	UPROPERTY(EditAnywhere)
	int32 Price = 0;

	UPROPERTY(EditAnywhere)
	FString Name;

	UPROPERTY(EditAnywhere)
	UTexture2D* Image = nullptr;

	UPROPERTY(EditAnywhere)
	UStaticMesh* Mesh = nullptr;
};

UCLASS()
class FFL_API UShopDataTable : public UDataTable
{
	GENERATED_BODY()
	
};
