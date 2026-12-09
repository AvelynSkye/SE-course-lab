#include <iostream>
#include <iterator>
#include <string>

#include "infra/csv_util.h"

int main() {
  const std::string input(std::istreambuf_iterator<char>(std::cin), {});
  if (input.empty()) return 0;
  const std::string value = input.substr(1);
  if (input[0] == 'I') {
    campus::domain::Id id = 0;
    campus::infra::ParseId(value, &id);
  } else if (input[0] == 'N') {
    campus::infra::ParseId(value, nullptr);
  } else if (input[0] == 'B') {
    bool result = false;
    campus::infra::ParseBoolValue(value, &result);
  } else if (input[0] == 'C') {
    const auto fields = campus::infra::SplitCsv(value);
    campus::infra::JoinCsv(fields);
  }
  return 0;
}
