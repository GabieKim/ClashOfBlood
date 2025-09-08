// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/AnimInstanceSR.h"
#include "SR/Character_SR.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "../FFLCharacter.h"
#include "Net/UnrealNetwork.h"
#include "HA/LobbyCharacter.h"

void UAnimInstanceSR::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	Player = Cast<ACharacter_SR>(GetOwningActor());
	MasterPlayer = Cast<AFFLCharacter>(GetOwningActor());
	LobbyPlayer = Cast<ALobbyCharacter>(GetOwningActor());

	if (Player != nullptr && MasterPlayer == nullptr)
	{
		PlayerMovement = Player->GetCharacterMovement();
		//UE_LOG(LogTemp, Warning, TEXT("PlayerMovement from CharacterSr"));
	}
	if (MasterPlayer != nullptr && Player == nullptr)
	{
		PlayerMovement = MasterPlayer->GetCharacterMovement();
		//UE_LOG(LogTemp, Warning, TEXT("PlayerMovement from MasterPlayer"));
	}
	if (LobbyPlayer != nullptr && Player == nullptr)
	{
		PlayerMovement = LobbyPlayer->GetCharacterMovement();
	}
}

void UAnimInstanceSR::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if(MasterPlayer) bIsDead = MasterPlayer->bIsDead;
	
	if (Player == nullptr || PlayerMovement == nullptr) return;
	if (MasterPlayer == nullptr || PlayerMovement == nullptr) return;
	if (LobbyPlayer == nullptr || PlayerMovement == nullptr) return;

	FVector Velocity = PlayerMovement->Velocity;

	// ���� �ӷ� �� ��������
	if (Velocity.IsNearlyZero())
	{
		Speed = 0;
	}
	else
	{
		Speed = Velocity.Size2D();
	}

	
	
	// ���� ������ ������ ��������
	Degree = GetDegreeOfVelocity(Velocity, MasterPlayer->GetActorForwardVector(), MasterPlayer->GetActorRightVector());

	// �÷��̾��� �� ���� ���� Ȯ��
	bHasPistol = MasterPlayer->GetOwningWeapon() != nullptr;
	
	//bIsDead = MasterPlayer->bisDead;
}

float UAnimInstanceSR::GetDegreeOfVelocity(FVector& Velocity, FVector ForwardVec, FVector RightVec)
{
	float Angle = 0;

	// �ӵ� ���Ͱ� ���� 0�� ������ ���� ����� ���� �ʴ´�.
	if (!Velocity.IsNearlyZero())
	{
		FVector NormalVelocity = Velocity.GetSafeNormal();

		// ���� ���� ��(����) ��������
		float Theta = FMath::Acos(FVector::DotProduct(NormalVelocity, ForwardVec));
		Angle = FMath::RadiansToDegrees(Theta);

		float CosT = FVector::DotProduct(NormalVelocity, RightVec);
		if (CosT < 0)
		{
			Angle *= -1.0f;
		}
	}

	return Angle;
}
