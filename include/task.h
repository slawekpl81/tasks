//
// Created by sj on 3.01.2026.
//
#pragma once
#include <chrono>
#include<unordered_map>
#include <vector>
#include <optional>

class Task

{
private:
    std::chrono::year_month_day date;
    bool done;
    std::unordered_map<std::string, std::string> data;

public:
    Task(const std::vector<std::string>& fields);
    // Task(std::string date);
    void set_today();
    void set_date(const std::chrono::year_month_day& t_date);
    void parse_date(const std::string& date_str);
    std::chrono::year_month_day get_date() const;
    void set_value(const std::string& key, const std::string& value);
    std::optional<std::string> get_value(const std::string& key) const;
    bool is_done() const;
    bool is_overdue() const;
    bool is_due_within(int days_limit) const;
};


