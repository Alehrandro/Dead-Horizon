#include "DHGameMode.h"
#include "DHCharacter.h"

ADHGameMode::ADHGameMode()
{
    DefaultPawnClass = ADHCharacter::StaticClass();
}
