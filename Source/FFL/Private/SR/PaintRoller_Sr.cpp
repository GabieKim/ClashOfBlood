// Fill out your copyright notice in the Description page of Project Settings.


#include "SR/PaintRoller_Sr.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

APaintRoller_Sr::APaintRoller_Sr()
{
	PrimaryActorTick.bCanEverTick = true;

	BoxComp->SetBoxExtent(FVector(40.0f, 60.0f, 15.0f));
	//MeshComp

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshCompRef(TEXT("/Game/Develop/May/Mesh/weapon/Roller02/SM_MayNewRoller.SM_MayNewRoller"));
	if (MeshCompRef.Object)
	{
		MeshComp->SetStaticMesh(MeshCompRef.Object);
	}
}
