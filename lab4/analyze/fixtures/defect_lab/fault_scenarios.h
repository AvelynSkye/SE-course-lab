#ifndef DEFECT_LAB_FAULT_SCENARIOS_H_
#define DEFECT_LAB_FAULT_SCENARIOS_H_

#include <map>
#include <string>
#include <utility>
#include <vector>

#include "domain/entities.h"
#include "infra/data_store.h"

namespace campus {
namespace experiment {

bool ExportRosterBuffered(const std::string& path);

class SnapshotRegistry {
 public:
  ~SnapshotRegistry();
  void Refresh(domain::Id user_id, domain::Id activity_id,
               const infra::DataStore& source);
  const infra::DataStore* Find(domain::Id user_id,
                               domain::Id activity_id) const;

 private:
  std::map<std::pair<domain::Id, domain::Id>, infra::DataStore*> snapshots_;
};

class StateCheckpoint {
 public:
  explicit StateCheckpoint(infra::DataStore* store);
  ~StateCheckpoint();
  void Rollback();

 private:
  infra::DataStore* store_;
  infra::DataStore* backup_;
};

bool FinalizeTicket(bool recover_after_failure);
domain::Id LookupRegistrationOwner(
    std::vector<domain::Registration>* registrations,
    domain::Id registration_id);
bool CompleteRosterExport(bool succeeded, std::string* summary);
domain::Id PromoteAtCapacity();
std::string RecordDeliveryResult(bool delivered);

}  // namespace experiment
}  // namespace campus

#endif  // DEFECT_LAB_FAULT_SCENARIOS_H_
