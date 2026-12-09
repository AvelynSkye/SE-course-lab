#include <iostream>
#include <string>
#include <vector>

#include "defect_lab/fault_scenarios.h"
#include "infra/data_store.h"

namespace {

void PrintUsage() {
  std::cout << "usage: campus_defect_lab "
               "<ML-1|ML-2|DF-1|DF-2|NP-1|NP-2|UAF-1|UAF-2>"
            << std::endl;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) {
    PrintUsage();
    return 2;
  }
  const std::string scenario = argv[1];
  if (scenario == "ML-1") {
    std::cout << campus::experiment::ExportRosterBuffered("") << std::endl;
    return 0;
  }
  if (scenario == "ML-2") {
    campus::infra::DataStore source;
    campus::experiment::SnapshotRegistry snapshots;
    snapshots.Refresh(1, 7, source);
    snapshots.Refresh(1, 7, source);
    std::cout << (snapshots.Find(1, 7) != nullptr) << std::endl;
    return 0;
  }
  if (scenario == "DF-1") {
    campus::infra::DataStore source;
    campus::experiment::StateCheckpoint checkpoint(&source);
    checkpoint.Rollback();
    return 0;
  }
  if (scenario == "DF-2") {
    std::cout << campus::experiment::FinalizeTicket(true) << std::endl;
    return 0;
  }
  if (scenario == "NP-1") {
    std::vector<campus::domain::Registration> registrations;
    std::cout << campus::experiment::LookupRegistrationOwner(&registrations, 99)
              << std::endl;
    return 0;
  }
  if (scenario == "NP-2") {
    std::cout << campus::experiment::CompleteRosterExport(true, nullptr)
              << std::endl;
    return 0;
  }
  if (scenario == "UAF-1") {
    std::cout << campus::experiment::PromoteAtCapacity() << std::endl;
    return 0;
  }
  if (scenario == "UAF-2") {
    std::cout << campus::experiment::RecordDeliveryResult(false) << std::endl;
    return 0;
  }
  PrintUsage();
  return 2;
}
