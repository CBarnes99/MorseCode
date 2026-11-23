#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StickyNoteBin.generated.h"

class UStaticMeshComponent;
class AStickyNote;

UCLASS()
class MORSECODE_API AStickyNoteBin : public AActor
{
	GENERATED_BODY()
	
public:	

	AStickyNoteBin();

	/**
		Called to delete a sticky note
		@param noteToDelete The note that you want to delete
	*/
	UFUNCTION(BlueprintCallable)
	void DeleteHeldNote(AStickyNote* noteToDelete);

protected:

	/** Base mesh for the bin */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UStaticMeshComponent* binMesh;

	virtual void BeginPlay() override;
};
