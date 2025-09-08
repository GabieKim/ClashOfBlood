// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "GameFramework/Actor.h"
#include "Item_heal.generated.h"

UCLASS()
class FFL_API AItem_heal : public AItem
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AItem_heal();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION()
	void OnHealOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSeep, const FHitResult& SweepResult);

private:
	class AFFLCharacter* player;

};
