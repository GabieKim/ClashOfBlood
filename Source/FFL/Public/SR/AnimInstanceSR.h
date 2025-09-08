// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "AnimInstanceSR.generated.h"

/**
 * 
 */
UCLASS()
class FFL_API UAnimInstanceSR : public UAnimInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MySettings")
	bool bStartAnim = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	bool bHasPistol = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MySettings")
	bool bHasPaintRoller = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MySettings")
	float Degree = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MySettings")
	float Speed = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MySettings")
	bool bIsDead = false;

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	FORCEINLINE void SetHasPistol(bool bSetorNoSet) { bHasPistol = bSetorNoSet;}

private:
	class ACharacter_SR* Player;
	class AFFLCharacter* MasterPlayer;
	class ALobbyCharacter* LobbyPlayer;
	class UCharacterMovementComponent* PlayerMovement;

	float GetDegreeOfVelocity(FVector& Velocity, FVector ForwardVec, FVector RightVec);
	
};
