#include "compute_grades.hpp"

#include <algorithm>
#include <iomanip>
#include <istream>
#include <iterator>
#include <ostream>
#include <sstream>
#include <stdexcept>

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
        << std::setw(8) << "Grade:" << s.course_grade << "\n\n";
    return out;
}

std::ostream& operator<<(std::ostream& out, const Gradebook& b) {
    std::ranges::copy(b.students, std::ostream_iterator<Student>{out});
    return out;
}