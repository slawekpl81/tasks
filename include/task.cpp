#include "task.h"
#include <iostream>
#include <sstream>


Task::Task(const std::vector<std::string>& fields)
{
    set_today();
    done = false;
    for (const auto& field : fields)
    {
        data[field] = " ";
    }
    // std::cout << "Create new Task\n";
}

void Task::set_today()
{
    const auto today = std::chrono::system_clock::now();
    this->date = std::chrono::year_month_day{std::chrono::floor<std::chrono::days>(today)};
}

void Task::set_date(const std::chrono::year_month_day& t_date)
{
    if (t_date.ok())
        this->date = t_date;
}

void Task::parse_date(const std::string& date_str)
{
    std::chrono::year_month_day temp{};
    std::istringstream ss{date_str};

    // Próba parsowania
    if (!(ss >> std::chrono::parse("%F", temp)))
    {
        std::cerr << "Format error: " << date_str << " (expected YYYY-MM-DD)" << std::endl;
        return;
    }

    if (temp.ok())
    {
        this->date = temp;
    }
    else
    {
        std::cerr << "Logical error: " << date_str << " is not a valid calendar date!" << std::endl;
    }
}

std::chrono::year_month_day Task::get_date() const
{
    return date;
}

void Task::set_value(const std::string& key, const std::string& value)
{
    if (data.contains(key))
    {
        // C++20 ma metodę contains()!
        data[key] = value;
    }
    else
    {
        std::cerr << "Error: Key " << key << " not found in Task fields.\n";
    }
}

std::optional<std::string> Task::get_value(const std::string& key) const
{
    auto it = data.find(key);
    if (it != data.end())
    {
        return it->second; // Zwraca zapakowany string
    }
    return std::nullopt; // Zwraca "nic" (pusty optional)
}

bool Task::is_done() const
{
    return this->done;
}

bool Task::is_overdue() const
{
    const auto today = std::chrono::year_month_day{
        std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())
    };
    // std::cout << "overdue..\n";
    return this->date < today; // Zwraca true, jeśli data zadania jest wcześniejsza niż dzisiaj
}

bool Task::is_due_within(int days_limit) const
{
    // 1. Pobierz dzisiejszą datę jako sys_days
    const auto today = std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now());

    // 2. Przelicz datę zadania na sys_days
    const std::chrono::sys_days task_date_days{this->date};

    // 3. Oblicz różnicę
    const auto diff = task_date_days - today;

    // 4. Sprawdź, czy termin jest w przyszłości (lub dziś)
    //    oraz czy mieści się w limicie
    return diff.count() >= 0 && diff.count() <= days_limit;
}
