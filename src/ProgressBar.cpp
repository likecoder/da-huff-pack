#include "ProgressBar.h"
#include <iostream>
#include <iomanip>

ProgressBar::ProgressBar(size_t total, const std::string& message)
    : total_(total), current_(0), message_(message), 
      last_percentage_(-1), finished_(false) {
}

ProgressBar::ProgressBar(ProgressBar&& other) noexcept
    : total_(other.total_), current_(other.current_),
      message_(std::move(other.message_)), last_percentage_(other.last_percentage_),
      finished_(other.finished_) {
    other.total_ = 0;
    other.current_ = 0;
    other.last_percentage_ = -1;
    other.finished_ = false;
}

ProgressBar& ProgressBar::operator=(ProgressBar&& other) noexcept {
    if (this != &other) {
        total_ = other.total_;
        current_ = other.current_;
        message_ = std::move(other.message_);
        last_percentage_ = other.last_percentage_;
        finished_ = other.finished_;
        other.total_ = 0;
        other.current_ = 0;
        other.last_percentage_ = -1;
        other.finished_ = false;
    }
    return *this;
}

void ProgressBar::Update(size_t current) {
    if (finished_) {
        return;
    }

    current_ = current;
    int percentage = static_cast<int>((static_cast<double>(current_) / total_) * 100);

    if (percentage != last_percentage_) {
        Display();
        last_percentage_ = percentage;
    }
}

void ProgressBar::Finish() {
    if (finished_) {
        return;
    }

    current_ = total_;
    Display();
    std::cout << "\n";
    finished_ = true;
}

void ProgressBar::Display() {
    const int bar_width = 50;
    int percentage = static_cast<int>((static_cast<double>(current_) / total_) * 100);
    int filled_width = static_cast<int>((static_cast<double>(current_) / total_) * bar_width);

    std::cout << message_ << ": [";
    for (int i = 0; i < bar_width; i++) {
        if (i < filled_width) {
            std::cout << "=";
        } else {
            std::cout << " ";
        }
    }
    std::cout << "] " << percentage << "%";
    std::cout << std::string(10, '\b') << std::flush;
}
