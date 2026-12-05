#include "LibertyCampaign.h"

#include <string.h>

namespace LibertyCampaign {

static const uint8_t SAVE_MAGIC[4] = { 'L', 'R', 'C', '1' };
static const uint16_t SAVE_VERSION = 1;
static const size_t SAVE_SIZE = 28;
static const uint32_t FLAG_LEDGER_SECURED = 1u;

static void Write16(uint8_t *out, uint16_t value)
{
	out[0] = (uint8_t)(value & 0xFF);
	out[1] = (uint8_t)((value >> 8) & 0xFF);
}

static void Write32(uint8_t *out, uint32_t value)
{
	out[0] = (uint8_t)(value & 0xFF);
	out[1] = (uint8_t)((value >> 8) & 0xFF);
	out[2] = (uint8_t)((value >> 16) & 0xFF);
	out[3] = (uint8_t)((value >> 24) & 0xFF);
}

static uint16_t Read16(const uint8_t *in)
{
	return (uint16_t)(in[0] | ((uint16_t)in[1] << 8));
}

static uint32_t Read32(const uint8_t *in)
{
	return (uint32_t)in[0] | ((uint32_t)in[1] << 8) |
		((uint32_t)in[2] << 16) | ((uint32_t)in[3] << 24);
}

static uint32_t Checksum(const uint8_t *data, size_t length)
{
	uint32_t hash = 2166136261u;
	for (size_t i = 0; i < length; ++i) {
		hash ^= data[i];
		hash *= 16777619u;
	}
	return hash;
}

Campaign::Campaign()
{
	Reset();
}

void Campaign::Reset()
{
	state.schemaVersion = SAVE_VERSION;
	state.firstJobStatus = MISSION_AVAILABLE;
	state.storyRoute = ROUTE_UNDECIDED;
	state.courierTrust = 0;
	state.dockUnionTrust = 0;
	state.fixerTrust = 0;
	state.cityHeat = 0;
	state.completedJobs = 0;
	state.storyFlags = 0;
}

const State &Campaign::GetState() const
{
	return state;
}

int16_t Campaign::ClampValue(int value)
{
	if (value < -100)
		return -100;
	if (value > 100)
		return 100;
	return (int16_t)value;
}

int16_t Campaign::ClampHeat(int value)
{
	if (value < 0)
		return 0;
	if (value > 100)
		return 100;
	return (int16_t)value;
}

bool Campaign::IsValid() const
{
	return state.schemaVersion == SAVE_VERSION &&
		state.firstJobStatus <= MISSION_COMPLETED &&
		state.storyRoute <= ROUTE_AGGRESSIVE &&
		state.courierTrust >= -100 && state.courierTrust <= 100 &&
		state.dockUnionTrust >= -100 && state.dockUnionTrust <= 100 &&
		state.fixerTrust >= -100 && state.fixerTrust <= 100 &&
		state.cityHeat >= 0 && state.cityHeat <= 100 &&
		(state.storyFlags & ~FLAG_LEDGER_SECURED) == 0;
}

bool Campaign::BeginFirstJob()
{
	if (state.firstJobStatus != MISSION_AVAILABLE)
		return false;
	state.firstJobStatus = MISSION_ACTIVE;
	return true;
}

bool Campaign::ResolveFirstJob(FirstJobChoice choice)
{
	if (state.firstJobStatus != MISSION_ACTIVE)
		return false;

	switch (choice) {
	case CHOICE_KEEP_IT_QUIET:
		state.storyRoute = ROUTE_QUIET;
		state.courierTrust = ClampValue(state.courierTrust + 15);
		state.dockUnionTrust = ClampValue(state.dockUnionTrust + 5);
		state.fixerTrust = ClampValue(state.fixerTrust + 10);
		state.cityHeat = ClampHeat(state.cityHeat - 10);
		break;
	case CHOICE_BURN_THE_LEDGER:
		state.storyRoute = ROUTE_AGGRESSIVE;
		state.courierTrust = ClampValue(state.courierTrust - 10);
		state.dockUnionTrust = ClampValue(state.dockUnionTrust - 15);
		state.fixerTrust = ClampValue(state.fixerTrust + 5);
		state.cityHeat = ClampHeat(state.cityHeat + 20);
		break;
	default:
		return false;
	}

	state.storyFlags |= FLAG_LEDGER_SECURED;
	++state.completedJobs;
	state.firstJobStatus = MISSION_COMPLETED;
	return true;
}

bool Campaign::Serialize(uint8_t *output, size_t capacity, size_t *written) const
{
	if (written)
		*written = 0;
	if (!output || capacity < SAVE_SIZE || !IsValid())
		return false;

	memcpy(output, SAVE_MAGIC, sizeof(SAVE_MAGIC));
	Write16(output + 4, SAVE_VERSION);
	output[6] = state.firstJobStatus;
	output[7] = state.storyRoute;
	Write16(output + 8, (uint16_t)state.courierTrust);
	Write16(output + 10, (uint16_t)state.dockUnionTrust);
	Write16(output + 12, (uint16_t)state.fixerTrust);
	Write16(output + 14, (uint16_t)state.cityHeat);
	Write32(output + 16, state.completedJobs);
	Write32(output + 20, state.storyFlags);
	Write32(output + 24, Checksum(output, 24));

	if (written)
		*written = SAVE_SIZE;
	return true;
}

bool Campaign::Deserialize(const uint8_t *input, size_t length)
{
	if (!input || length != SAVE_SIZE || memcmp(input, SAVE_MAGIC, sizeof(SAVE_MAGIC)) != 0)
		return false;
	if (Read16(input + 4) != SAVE_VERSION || Read32(input + 24) != Checksum(input, 24))
		return false;

	State loaded;
	loaded.schemaVersion = SAVE_VERSION;
	loaded.firstJobStatus = input[6];
	loaded.storyRoute = input[7];
	loaded.courierTrust = (int16_t)Read16(input + 8);
	loaded.dockUnionTrust = (int16_t)Read16(input + 10);
	loaded.fixerTrust = (int16_t)Read16(input + 12);
	loaded.cityHeat = (int16_t)Read16(input + 14);
	loaded.completedJobs = Read32(input + 16);
	loaded.storyFlags = Read32(input + 20);

	State previous = state;
	state = loaded;
	if (!IsValid()) {
		state = previous;
		return false;
	}
	return true;
}

}
