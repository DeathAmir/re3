# In-game campaign prototype

The first three original missions are connected to the game update loop through `LibertyCampaignRuntime`.

## Controls

- **F6** starts the next mission or pauses the current mission.
- **F7** advances the current objective in this first playable scripting pass.
- **F8** selects the first choice.
- **F9** selects the second choice.
- **F10** selects the third choice when available.

The campaign uses the existing HUD help-message system and runs after the original script processor in `CGame::Process`. The first mission also updates the versioned campaign state object.

Objective progression is developer-triggered in this pass; it is not yet driven by world triggers, NPC interaction, vehicle state, or location volumes. The mission data JSON remains the authored content reference; this runtime pass uses compiled definitions to avoid adding a new JSON dependency to the executable.

The original mission system and original save files are not modified.
