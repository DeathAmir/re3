#include "../src/campaign/LibertyCampaign.h"

#include <assert.h>
#include <stdint.h>
#include <string.h>

using namespace LibertyCampaign;

int main()
{
	Campaign campaign;
	assert(campaign.GetState().firstJobStatus == MISSION_AVAILABLE);
	assert(campaign.BeginFirstJob());
	assert(!campaign.BeginFirstJob());
	assert(!campaign.ResolveFirstJob((FirstJobChoice)99));
	assert(campaign.ResolveFirstJob(CHOICE_KEEP_IT_QUIET));
	assert(campaign.GetState().firstJobStatus == MISSION_COMPLETED);
	assert(campaign.GetState().storyRoute == ROUTE_QUIET);
	assert(campaign.GetState().completedJobs == 1);

	uint8_t buffer[28];
	size_t written = 0;
	assert(campaign.Serialize(buffer, sizeof(buffer), &written));
	assert(written == sizeof(buffer));

	Campaign loaded;
	assert(loaded.Deserialize(buffer, written));
	assert(loaded.GetState().courierTrust == 15);
	assert(loaded.GetState().cityHeat == 0);
	assert(loaded.GetState().storyFlags == 1);

	uint8_t damaged[28];
	memcpy(damaged, buffer, sizeof(damaged));
	damaged[8] ^= 0x40;
	assert(!loaded.Deserialize(damaged, sizeof(damaged)));
	assert(loaded.GetState().courierTrust == 15);
	assert(!loaded.Deserialize(buffer, sizeof(buffer) - 1));

	Campaign aggressive;
	assert(aggressive.BeginFirstJob());
	assert(aggressive.ResolveFirstJob(CHOICE_BURN_THE_LEDGER));
	assert(aggressive.GetState().storyRoute == ROUTE_AGGRESSIVE);
	assert(aggressive.GetState().cityHeat == 20);
	assert(aggressive.GetState().dockUnionTrust == -15);

	return 0;
}
