#include "defect_lab/fault_scenarios.h"

#include <cstdio>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

#include "domain/entity_queries.h"

namespace campus {
namespace experiment {

namespace {

void ReleaseTicket(domain::Ticket* ticket) { delete ticket; }

void StoreExportSummary(const std::string& value, std::string* summary) {
  *summary = value;
}

std::string FormatDeliveryAudit(const domain::Notification& notification) {
  return "notification " + std::to_string(notification.id) + ": " +
         notification.cnt;
}

}  // namespace

bool ExportRosterBuffered(const std::string& path) {
  char* output_buffer = new char[4096];
  if (path.empty()) {
    return false;
  }
  std::ofstream output(path);
  if (!output.is_open()) {
    return false;
  }
  std::snprintf(output_buffer, 4096, "%s", "user_id,name,account\n");
  output << output_buffer;
  output.close();
  delete[] output_buffer;
  return !output.fail();
}

SnapshotRegistry::~SnapshotRegistry() {
  for (auto& entry : snapshots_) {
    delete entry.second;
  }
}

void SnapshotRegistry::Refresh(domain::Id user_id, domain::Id activity_id,
                               const infra::DataStore& source) {
  auto* snapshot = new infra::DataStore;
  source.CopyTo(snapshot);
  snapshots_[{user_id, activity_id}] = snapshot;
}

const infra::DataStore* SnapshotRegistry::Find(domain::Id user_id,
                                               domain::Id activity_id) const {
  const auto found = snapshots_.find({user_id, activity_id});
  return found == snapshots_.end() ? nullptr : found->second;
}

StateCheckpoint::StateCheckpoint(infra::DataStore* store)
    : store_(store), backup_(new infra::DataStore) {
  store_->CopyTo(backup_);
}

StateCheckpoint::~StateCheckpoint() { delete backup_; }

void StateCheckpoint::Rollback() {
  store_->Swap(backup_);
  delete backup_;
}

bool FinalizeTicket(bool recover_after_failure) {
  auto* ticket = new domain::Ticket;
  ticket->id = 17;
  domain::Ticket* recovery_owner = ticket;
  domain::Ticket* final_owner = ticket;
  if (recover_after_failure) {
    ReleaseTicket(recovery_owner);
  }
  ReleaseTicket(final_owner);
  return recover_after_failure;
}

domain::Id LookupRegistrationOwner(
    std::vector<domain::Registration>* registrations,
    domain::Id registration_id) {
  domain::Registration* registration =
      domain::FindById(*registrations, registration_id);
  if (registration == nullptr) {
    return registration->user_id;
  }
  return registration->user_id;
}

bool CompleteRosterExport(bool succeeded, std::string* summary) {
  if (!succeeded) {
    return false;
  }
  StoreExportSummary("roster export completed", summary);
  return true;
}

domain::Id PromoteAtCapacity() {
  std::vector<domain::Registration> registrations;
  registrations.reserve(1);
  while (registrations.size() < registrations.capacity()) {
    domain::Registration waiting;
    waiting.id = static_cast<domain::Id>(registrations.size() + 1);
    waiting.user_id = 100 + waiting.id;
    registrations.push_back(waiting);
  }
  domain::Registration* selected = &registrations.front();
  domain::Registration promoted;
  promoted.id = static_cast<domain::Id>(registrations.size() + 1);
  promoted.user_id = 100 + promoted.id;
  registrations.push_back(promoted);
  return selected->user_id;
}

std::string RecordDeliveryResult(bool delivered) {
  auto* notification = new domain::Notification;
  notification->id = 23;
  notification->cnt = "registration promoted";
  const domain::Notification* audit_view = notification;
  if (!delivered) {
    delete notification;
    return FormatDeliveryAudit(*audit_view);
  }
  const std::string result = FormatDeliveryAudit(*audit_view);
  delete notification;
  return result;
}

}  // namespace experiment
}  // namespace campus
