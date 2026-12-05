#ifndef LIBERTY_REIMAGINED_CAMPAIGN_H
#define LIBERTY_REIMAGINED_CAMPAIGN_H

#include <stddef.h>
#include <stdint.h>

namespace LibertyCampaign {

enum MissionStatus {
	MISSION_LOCKED = 0,
	MISSION_AVAILABLE = 1,
	MISSION_ACTIVE = 2,
	MISSION_COMPLETED = 3
};

enum FirstJobChoice {
	CHOICE_KEEP_IT_QUIET = 0,
	CHOICE_BURN_THE_LEDGER = 1
};

enum StoryRoute {
	ROUTE_UNDECIDED = 0,
	ROUTE_QUIET = 1,
	ROUTE_AGGRESSIVE = 2
};

struct State {
	uint16_t schemaVersion;
	uint8_t firstJobStatus;
	uint8_t storyRoute;
	int16_t courierTrust;
	int16_t dockUnionTrust;
	int16_t fixerTrust;
	int16_t cityHeat;
	uint32_t completedJobs;
	uint32_t storyFlags;
};

class Campaign {
public:
	Campaign();

	void Reset();
	const State &GetState() const;
	bool BeginFirstJob();
	bool ResolveFirstJob(FirstJobChoice choice);
	bool Serialize(uint8_t *output, size_t capacity, size_t *written) const;
	bool Deserialize(const uint8_t *input, size_t length);

private:
	State state;
	static int16_t ClampValue(int value);
	static int16_t ClampHeat(int value);
	bool IsValid() const;
};

}

#endif
