//
// Created by sj on 3.01.2026.
//

#include "task.h"
#include <cassert>
#include <vector>
#include <string>
#include <chrono>
#include <iostream>

int main()
{
    const std::vector<std::string> fields = {"szyb", "rejon"};
    Task t(fields);

    t.set_value("szyb", "materialowy");
    assert(t.get_value("szyb")=="materialowy");
    assert(t.get_value("szyby")==std::nullopt);

    t.parse_date("2026-10-03");
    auto ymd = t.get_date();
    assert(ymd.ok());
    assert(static_cast<int>(ymd.year())==2026);

    // Ustawiamy datę na jutro (dzisiaj + 1 dzień)
    const auto today = std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now());
    t.set_date(std::chrono::year_month_day{today + std::chrono::days{1}});

    assert(t.is_due_within(30) == true); // Jutro jest w ciągu 30 dni
    assert(t.is_due_within(0) == false); // Jutro nie jest dzisiaj

    t.set_date(std::chrono::year_month_day{today - std::chrono::days{10}});
    assert(t.is_overdue() == true);

    std::cout << "TEST OK!\n";

    return 0;
}
