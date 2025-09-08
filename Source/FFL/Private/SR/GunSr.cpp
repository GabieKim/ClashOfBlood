// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/GunSr.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

AGunSr::AGunSr()
{
	PrimaryActorTick.bCanEverTick = true;

	BoxComp->SetBoxExtent(FVector(5.0f, 15.0f, 10.0f));
	//MeshComp

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshCompRef(TEXT("/Game/Develop/May/Mesh/weapon/gun2/SM_P01.SM_P01"));
	if (MeshCompRef.Object)
	{
		MeshComp->SetStaticMesh(MeshCompRef.Object);
	}
}
