#include <iostream>
#include <string>
#include <vector>

#include "infra/security.h"

namespace {
struct Case {
  const char* name;
  std::string code;
  bool valid;
};
}  // namespace

int main() {
  using campus::infra::TicketCodeGenerator;
  const std::string good = "12345678-1234-4abc-8abc-123456789abc";
  std::vector<Case> cases = {
      {"empty", "", false},
      {"too_short", good.substr(0, 35), false},
      {"too_long", good + "0", false},
      {"valid_lowercase", good, true},
      {"valid_uppercase", "ABCDEF12-ABCD-4ABC-BABC-ABCDEF123456", true},
      {"missing_separator_8", "12345678_1234-4abc-8abc-123456789abc", false},
      {"missing_separator_13", "12345678-1234_4abc-8abc-123456789abc", false},
      {"missing_separator_18", "12345678-1234-4abc_8abc-123456789abc", false},
      {"missing_separator_23", "12345678-1234-4abc-8abc_123456789abc", false},
      {"wrong_version", "12345678-1234-5abc-8abc-123456789abc", false},
      {"variant_7", "12345678-1234-4abc-7abc-123456789abc", false},
      {"variant_8", good, true},
      {"variant_9", "12345678-1234-4abc-9abc-123456789abc", true},
      {"variant_a", "12345678-1234-4abc-aabc-123456789abc", true},
      {"variant_b", "12345678-1234-4abc-babc-123456789abc", true},
      {"variant_A", "12345678-1234-4abc-Aabc-123456789abc", true},
      {"variant_B", "12345678-1234-4abc-Babc-123456789abc", true},
      {"variant_c", "12345678-1234-4abc-cabc-123456789abc", false},
      {"invalid_first_hex", "g2345678-1234-4abc-8abc-123456789abc", false},
      {"invalid_last_hex", "12345678-1234-4abc-8abc-123456789abg", false},
      {"embedded_space", "12345678-1234-4abc-8abc-123456789a c", false},
  };
  int failed = 0;
  for (const auto& test : cases) {
    const bool actual = TicketCodeGenerator::IsValid(test.code);
    std::cout << (actual == test.valid ? "[PASS] " : "[FAIL] ") << test.name
              << '\n';
    if (actual != test.valid) ++failed;
  }
  const std::string generated = TicketCodeGenerator::Generate();
  if (!TicketCodeGenerator::IsValid(generated)) {
    std::cerr << "[FAIL] generated_code\n";
    ++failed;
  } else {
    std::cout << "[PASS] generated_code\n";
  }
  std::cout << "cases=" << cases.size() + 1 << " failures=" << failed << '\n';
  return failed == 0 ? 0 : 1;
}
