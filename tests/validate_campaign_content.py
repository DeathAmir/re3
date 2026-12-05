import json
from pathlib import Path

path = Path("gamefiles/campaign/the_quiet_ledger.json")
data = json.loads(path.read_text(encoding="utf-8"))
assert data["schema"] == 1
assert data["campaign"] == "the_quiet_ledger"
missions = data["missions"]
assert len(missions) >= 3
ids = [mission["id"] for mission in missions]
assert len(ids) == len(set(ids))
known = set(ids)
for mission in missions:
    assert mission["title"] and mission["contact"]
    assert mission["objectives"]
    assert mission["choice"]["options"]
    assert mission["failure"]["retry"] is True
    assert len({objective["id"] for objective in mission["objectives"]}) == len(mission["objectives"])
    for option in mission["choice"]["options"]:
        assert option["id"] and option["label"]
        assert isinstance(option["effects"], dict)
print(f"Validated {len(missions)} Liberty Reimagined missions")
