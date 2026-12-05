#include "common.h"
#include "LibertyCampaignRuntime.h"
#include "LibertyCampaign.h"
#include "Hud.h"
#include "Pad.h"

namespace {

enum RuntimeState {
	RUNTIME_IDLE,
	RUNTIME_OBJECTIVES,
	RUNTIME_CHOICE,
	RUNTIME_COMPLETE
};

struct MissionDefinition {
	const char *title;
	const char *contact;
	const char *briefing;
	const char *objectives[5];
	int objectiveCount;
	const char *choicePrompt;
	const char *choiceA;
	const char *choiceB;
	const char *choiceC;
};

static const MissionDefinition missions[] = {
	{
		"DEAD DROP", "MARA VELEZ",
		"Nico is missing. Recover his parcel from the Portland freight terminal and bring it back to Mara.",
		{"Meet Mara at her garage", "Reach the Portland freight terminal", "Search the damaged loading locker", "Escape the terminal pursuit", "Return the parcel to Mara"},
		5, "What happens to the ledger?", "Keep it quiet", "Burn the ledger", 0
	},
	{
		"A FAVOR ON THE WATERFRONT", "JONAH PIKE",
		"A clinic shipment has been redirected. Find the container and get it to the union storage yard.",
		{"Find the clinic container truck", "Secure the shipment", "Deliver it to the union storage yard", 0, 0},
		3, "How do you handle the transfer?", "Move it quietly", "Force the roadblock", 0
	},
	{
		"THE MAN WHO PAYS TWICE", "SILAS ROOK",
		"A duplicate ledger page is missing. Recover it and decide who receives the information.",
		{"Reach the market meeting point", "Recover the duplicate ledger page", "Choose who receives the page", 0, 0},
		3, "Who gets the page?", "Give it to Silas", "Give it to Detective Mercer", "Return it to Mara"
	}
};

static RuntimeState state = RUNTIME_IDLE;
static int missionIndex = 0;
static int objectiveIndex = 0;
static LibertyCampaign::Campaign campaign;
static wchar helpText[256];

static void Show(const char *message)
{
	int i = 0;
	while (message[i] && i < 254) {
		helpText[i] = (wchar)message[i];
		++i;
	}
	helpText[i] = 0;
	CHud::SetHelpMessage(helpText, true);
}

static void StartMission()
{
	if (missionIndex >= (int)(sizeof(missions) / sizeof(missions[0]))) {
		state = RUNTIME_COMPLETE;
		Show("THE QUIET LEDGER: OPENING CHAPTER COMPLETE");
		return;
	}
	objectiveIndex = 0;
	state = RUNTIME_OBJECTIVES;
	if (missionIndex == 0)
		campaign.BeginFirstJob();
	Show(missions[missionIndex].briefing);
}

static void Choose(int choice)
{
	const MissionDefinition &mission = missions[missionIndex];
	if (choice == 2 && !mission.choiceC)
		return;
	if (missionIndex == 0)
		campaign.ResolveFirstJob(choice == 0 ?
			LibertyCampaign::CHOICE_KEEP_IT_QUIET :
			LibertyCampaign::CHOICE_BURN_THE_LEDGER);
	state = RUNTIME_COMPLETE;
	Show(choice == 0 ? "CHOICE RECORDED: QUIET ROUTE" :
		(choice == 1 ? "CHOICE RECORDED: AGGRESSIVE ROUTE" :
			"CHOICE RECORDED: NEIGHBORHOOD ROUTE"));
	++missionIndex;
}

}

void LibertyCampaignRuntime::Reset()
{
	state = RUNTIME_IDLE;
	missionIndex = 0;
	objectiveIndex = 0;
	campaign.Reset();
}

void LibertyCampaignRuntime::Process()
{
	CPad *pad = CPad::GetPad(0);
	if (!pad)
		return;

	if (pad->GetFJustDown(5)) {
		if (state == RUNTIME_IDLE || state == RUNTIME_COMPLETE)
			StartMission();
		else {
			state = RUNTIME_IDLE;
			Show("THE QUIET LEDGER: MISSION PAUSED");
		}
		return;
	}

	if (state == RUNTIME_OBJECTIVES) {
		if (pad->GetFJustDown(6)) {
			const MissionDefinition &mission = missions[missionIndex];
			++objectiveIndex;
			if (objectiveIndex >= mission.objectiveCount) {
				state = RUNTIME_CHOICE;
				Show(mission.choicePrompt);
			} else {
				Show(mission.objectives[objectiveIndex]);
			}
		}
		return;
	}

	if (state == RUNTIME_CHOICE) {
		if (pad->GetFJustDown(7))
			Choose(0);
		else if (pad->GetFJustDown(8))
			Choose(1);
		else if (pad->GetFJustDown(9))
			Choose(2);
	}
}
