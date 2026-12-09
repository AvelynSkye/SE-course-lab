#include <iostream>
#include <stdexcept>
#include <string>

#include "app/app_context.h"
#include "app/seed.h"
#include "domain/enums.h"
#include "infra/data_store.h"
#include "infra/security.h"
#include "service/audit_service.h"
#include "service/auth_service.h"
#include "service/notification_service.h"
#include "service/registration_service.h"
#include "service/role_service.h"
#include "service/session_service.h"
#include "service/stats_service.h"
#include "service/ticket_service.h"

namespace {
void Need(bool ok, const char* step) {
  if (!ok) throw std::runtime_error(step);
  std::cout << "[PASS] " << step << '\n';
}
}  // namespace

int main() {
  try {
    campus::infra::DataStore db;
    campus::service::AuditService audit(&db);
    campus::service::RoleService roles(&db, &audit);
    campus::service::AuthService auth(&db, &audit, &roles);
    campus::service::NotificationService notices(&db, &audit, &roles);
    campus::service::TicketService tickets(&db, &roles, &audit);
    campus::service::SessionService sessions(&db, &roles, &audit, &notices,
                                             &tickets);
    campus::service::RegistrationService registrations(&db, &roles, &audit,
                                                       &notices, &tickets);
    campus::service::StatsService stats(&db, &roles, &audit);
    campus::app::AppContext context{};
    context.db = &db;
    context.tkts = &tickets;
    campus::app::SeedDemoData(&context);

    campus::domain::Id student1 = 0, student2 = 0, organizer = 0, admin = 0;
    Need(auth.Login("student1", "123456", &student1).ok,
         "auth: student1 login");
    Need(auth.ChangePassword(student1, "123456", "abcdef").ok,
         "auth: student1 ready");
    Need(auth.Login("student2", "123456", &student2).ok,
         "auth: student2 login");
    Need(auth.ChangePassword(student2, "123456", "abcdef").ok,
         "auth: student2 ready");
    Need(auth.Login("organizer", "123456", &organizer).ok,
         "auth: organizer login");
    Need(auth.ChangePassword(organizer, "123456", "abcdef").ok,
         "auth: organizer ready");
    Need(auth.Login("admin", "123456", &admin).ok, "auth: admin login");
    Need(auth.ChangePassword(admin, "123456", "abcdef").ok,
         "auth: admin ready");

    const auto original = db.regs().front();
    Need(original.user_id == student2, "fixture: occupied seat");
    Need(sessions.FindLogicalSession(original.logical_session_id) != nullptr,
         "session: published session exists");
    std::string detail;
    Need(
        registrations
            .Register(student1, original.logical_session_id,
                      original.logical_category_id, "integration-wait", &detail)
            .ok,
        "registration: waitlist accepted");
    const auto mine = registrations.RegistrationsOf(student1);
    Need(
        mine.size() == 2 && mine.back().status ==
                                campus::domain::RegistrationStatus::kWaitlisted,
        "registration: waitlist state");
    const auto wait_id = mine.back().id;
    Need(registrations.Cancel(student2, original.id, &detail).ok,
         "registration: previous holder cancels");
    auto* promoted = registrations.Find(wait_id);
    Need(
        promoted != nullptr &&
            promoted->status == campus::domain::RegistrationStatus::kRegistered,
        "registration: automatic promotion");
    auto* ticket = tickets.FindByRegistration(wait_id);
    Need(ticket != nullptr &&
             campus::infra::TicketCodeGenerator::IsValid(ticket->code),
         "ticket: valid code issued");
    Need(!notices.History(student1).empty(),
         "notification: promotion delivered");
    const auto summary = stats.QueryStats(organizer, db.acts().front().id);
    Need(summary.size() == 1 && summary.front().regN == 1 &&
             summary.front().cancelled == 1 && summary.front().wlN == 0,
         "stats: final counts consistent");
    Need(!audit.Recent(admin, 20).empty(), "audit: workflow recorded");
    std::cout << "integration_modules=9 failures=0\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << "[FAIL] " << error.what() << '\n';
    return 1;
  }
}
