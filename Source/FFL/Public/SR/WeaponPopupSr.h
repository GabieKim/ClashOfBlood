// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponPopupSr.generated.h"

UCLASS()
class FFL_API AWeaponPopupSr : public AActor
{
	GENERATED_BODY()
	
public:	
	AWeaponPopupSr();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

public:
	/* Basic Setting */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	class UBoxComponent* BoxCollider;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mesh")
	class UStaticMeshComponent* MeshComp;

	/* Widget */
	UPROPERTY(EditAnywhere, Category = "Widget")
	TSubclassOf<class UCharacterChoiceSr> CharacterChoiceWidgetRef;
	UPROPERTY(EditAnywhere, Category = "Widget")
	class UCharacterChoiceSr* CharacterChoiceWidget;

	
	/* Weapon */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wepon")
	TArray<FName> Weapons;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* PreviousViewTarget;

	/* ETC */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class APlayerController* MyPlayerController;
	
public:
	UFUNCTION()
	void PopupActorOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void CancelAction();
	UFUNCTION()
	void MyDelayedFunction();
	UFUNCTION(BlueprintCallable)
	void SetCollisionEnabled();
};
