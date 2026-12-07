#include <iostream>
#include <optional>
#include <string_view>

enum class Outcome { accepted, denied };

struct AuditRecord {
    Outcome outcome;
    std::string_view internalTag;
};

std::optional<std::string_view> publicStatus(const AuditRecord& record) {
    switch (record.outcome) {
        case Outcome::accepted:
            return "accepted";
        case Outcome::denied:
            return "denied";
    }
    return std::nullopt;
}

bool check(std::string_view label,
           std::optional<std::string_view> observed,
           std::optional<std::string_view> expected) {
    const bool passed = observed == expected;
    std::cout << label << ": " << (passed ? "pass" : "review") << '\n';
    return passed;
}

int main() {
    const AuditRecord accepted{Outcome::accepted, "fixture-a"};
    const AuditRecord acceptedAgain{Outcome::accepted, "fixture-b"};
    const AuditRecord denied{Outcome::denied, "fixture-c"};
    const AuditRecord unsupported{static_cast<Outcome>(99), "fixture-d"};

    const bool acceptance = check("accepted", publicStatus(accepted), "accepted");
    const bool isolation = check("independent of internal tag",
                                 publicStatus(acceptedAgain), "accepted");
    const bool denial = check("denied", publicStatus(denied), "denied");
    const bool fallback = check("unsupported status", publicStatus(unsupported),
                                std::nullopt);
    return acceptance && isolation && denial && fallback ? 0 : 1;
}
