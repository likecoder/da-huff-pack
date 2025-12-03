#pragma once

#include <string>

class ProgressBar {
public:
    explicit ProgressBar(size_t total, const std::string& message = "Processing");
    ~ProgressBar() = default;

    ProgressBar(const ProgressBar&) = delete;
    ProgressBar& operator=(const ProgressBar&) = delete;

    ProgressBar(ProgressBar&&) noexcept;
    ProgressBar& operator=(ProgressBar&&) noexcept;

    void Update(size_t current);
    void Finish();

private:
    void Display();

    size_t total_;
    size_t current_;
    std::string message_;
    int last_percentage_;
    bool finished_;
};
