// Fill out your copyright notice in the Description page of Project Settings.


#include "Item2.h"

// Sets default values
AItem2::AItem2()
{
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);
	
	PrimaryActorTick.bCanEverTick = true;

	RotationSpeed = FMath::RandRange(200.0f, 800.0f);
	MoveSpeed = FMath::RandRange(100.0f, 500.0f);
	MaxRange = FMath::RandRange(200.0f, 800.0f);

}

// Called when the game starts or when spawned
void AItem2::BeginPlay()
{
	Super::BeginPlay();
	
	SetActorScale3D(FVector(1.0f));
	
	StartLocation = GetActorLocation();

	GetWorld()->GetTimerManager().SetTimer(timer, this, &AItem2::CheckTurn, 3.0f, true);
}

// Called every frame
void AItem2::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!FMath::IsNearlyZero(RotationSpeed))
	{
		AddActorLocalRotation(FRotator(0.0f, RotationSpeed * DeltaTime, 0.0f));
	}
	if (!FMath::IsNearlyZero(MoveSpeed))
	{
		AddActorWorldOffset(FVector(0.0f, 0.0f, MoveSpeed * DeltaTime));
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
void AItem2::CheckTurn()
{
	FVector CurVector = GetActorLocation();
	if (Spawn)
	{
		FVector Location = GetActorLocation() + FVector(FMath::RandRange(-500, 500), 0, 0);
		 GetWorld()->SpawnActor<AItem2>(Spawn, Location, FRotator::ZeroRotator);
			

	}//GetWorld()->SpawnActor<AActorRotator>(AActorRotator::StaticClass(), SpawnLocation, FRotator::ZeroRotator);


}

/*else if (DistanceMoved <= 0.0f)
	{
		MovementDirection = 1.0f;  // 방향을 다시 위로 바꿈
	}
	float DistanceMoved = FVector::Dist(StartLocation, GetActorLocation());
	if (DistanceMoved >= MaxRange)
	{
		MoveSpeed = -MoveSpeed;
	}*/



