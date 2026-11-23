#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "I_Interactable.h"
#include "StickyNoteStack.generated.h"

class UStaticMeshComponent;
class AStickyNote;

UCLASS()
class MORSECODE_API AStickyNoteStack : public AActor, public II_Interactable
{
	GENERATED_BODY()
	
public:	

	AStickyNoteStack();

protected:

	/** The base mesh for this sticky note stack */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* stickyNoteStackMesh;

	/** Class of the sticky notes, used to spawn a sticky note */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<AStickyNote> stickyNoteClass;

	/** 
		Spawns a new sticky note
		@return The newly spawned sticky note
	*/
	UFUNCTION(BlueprintCallable)
	AStickyNote* SpawnStickyNote();

	virtual void BeginPlay() override;

	virtual void Interact(AActor* interactor) override;
};
