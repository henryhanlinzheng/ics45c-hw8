#include "compute_grades.hpp"

#include <algorithm>
#include <iomanip>
#include <istream>
#include <iterator>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <array>
#include <cmath>
#include <numeric>
#include <tuple>

std::istream& operator>>(std::istream& in, Student& s) {
    s = Student{};
    std::string line;
    bool read_any = false;
    while (std::getline(in, line)) {
        std::istringstream fields{line};
        std::string keyword;
        if (!(fields >> keyword)) {
            if (read_any) break;
            continue;
        }
        read_any = true;
        if (keyword == "Name") {
            fields >> s.first_name;
            std::getline(fields >> std::ws, s.last_name);
        } else if (keyword == "Quiz") {
            s.quiz.assign(std::istream_iterator<int>{fields}, std::istream_iterator<int>{});
        } else if (keyword == "HW") {
            s.hw.assign(std::istream_iterator<int>{fields}, std::istream_iterator<int>{});
        } else if (keyword == "Final") {
            fields >> s.final_score;
        }
    }
    if (read_any && in.eof()) in.clear(std::ios::eofbit);
    return in;
}

std::istream& operator>>(std::istream& in, Gradebook& b) {
    b.students.assign(std::istream_iterator<Student>{in}, std::istream_iterator<Student>{});
    return in;
}

std::ostream& operator<<(std::ostream& out, const Student& s) {
    out << std::left
        << std::setw(8) << "Name:" << s.first_name << ' ' << s.last_name << '\n'
        << std::setw(8) << "HW Ave:" << s.hw_avg << '\n'
        << std::setw(8) << "QZ Ave:" << s.quiz_avg << '\n'
        << std::setw(8) << "Final:" << s.final_score << '\n'
        << std::setw(8) << "Total:" << s.course_score << '\n'
        << std::setw(8) << "Grade:" << s.course_grade << '\n';
    return out;
}

std::ostream& operator<<(std::ostream& out, const Gradebook& b) {
    std::ranges::for_each(b.students, [&out](const Student& s) { out << s << '\n'; });
    return out;
}

void Student::validate() const {
    const auto check = [](int score) {
        if (score < 0 || score > 100)
            throw std::domain_error("Error: invalid percentage " + std::to_string(score));
    };
    std::ranges::for_each(quiz, check);
    std::ranges::for_each(hw, check);
    check(static_cast<int>(final_score));
}

void Gradebook::validate() const {
    std::ranges::for_each(students, &Student::validate);
}

void Student::compute_quiz_avg() {
    if (quiz.empty()) {
        quiz_avg = 0.0;
    } else if (quiz.size() == 1) {
        quiz_avg = quiz.front();
    } else {
        const int total = std::accumulate(quiz.begin(), quiz.end(), 0);
        quiz_avg = static_cast<double>(total - std::ranges::min(quiz)) / (quiz.size() - 1);
    }
}

void Student::compute_hw_avg() {
    hw_avg = hw.empty() ? 0.0
                        : static_cast<double>(std::accumulate(hw.begin(), hw.end(), 0)) / hw.size();
}

void Student::compute_course_score() {
    course_score = static_cast<int>(std::round(0.4 * quiz_avg + 0.3 * hw_avg + 0.3 * final_score));
}

void Student::compute_grade() {
    compute_quiz_avg();
    compute_hw_avg();
    compute_course_score();

    static constexpr std::array<std::pair<int, const char*>, 13> bands{{
        {97, "A+"}, {93, "A"}, {90, "A-"}, {87, "B+"}, {83, "B"}, {80, "B-"}, {77, "C+"},
        {73, "C"},  {70, "C-"}, {67, "D+"}, {63, "D"}, {60, "D-"}, {0, "F"},
    }};
    course_grade = std::ranges::partition_point(bands, [this](const auto& band) {
                       return course_score < band.first;
                   })->second;
}

void Gradebook::compute_grades() {
    std::ranges::for_each(students, &Student::compute_grade);
}

std::strong_ordering Student::operator<=>(const Student& other) const {
    return std::tie(last_name, first_name) <=> std::tie(other.last_name, other.first_name);
}

bool Student::operator==(const Student& other) const {
    return std::tie(last_name, first_name) == std::tie(other.last_name, other.first_name);
}

void Gradebook::sort() {
    std::ranges::sort(students);
}