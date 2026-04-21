// Fill out your copyright notice in the Description page of Project Settings.


#include "Item3.h"

// Sets default values
AItem3::AItem3()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RotationSpeed = 360.0f;
	MoveSpeed = 300.0f;
	MaxRange = 600.0f;

}

// Called when the game starts or when spawned
void AItem3::BeginPlay()
{
	Super::BeginPlay();
	
	StartLocation = GetActorLocation();
}

// Called every frame
void AItem3::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (!FMath::IsNearlyZero(RotationSpeed))
	{
		AddActorLocalRotation(FRotator(0.0f, 0.0f, RotationSpeed * DeltaTime));
	}

	if (!FMath::IsNearlyZero(MoveSpeed))
	{
		AddActorWorldOffset(FVector(0.0f, MoveSpeed * DeltaTime, MoveSpeed * DeltaTime * 2.0f));
	}
	
	
	float DistanceMoved = FVector::Dist(StartLocation, GetActorLocation());

	if (DistanceMoved >= MaxRange)
	{
		MoveSpeed = -MoveSpeed;
	}
	else if (FVector::DotProduct(GetActorLocation() - StartLocation, FVector(0, 0, 1)) < 0)
	{

		SetActorLocation(StartLocation);

		MoveSpeed = FMath::Abs(MoveSpeed);

	}

}



