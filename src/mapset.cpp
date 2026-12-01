#include "mapset.hpp"

#include <algorithm>
#include <cctype>
#include <istream>
#include <iterator>
#include <ostream>

std::string to_lowercase(const std::string& str) {
    std::string result;
    std::ranges::transform(str, std::back_inserter(result), [](unsigned char c) { return std::tolower(c); });
    return result;
}

std::set<std::string> load_stopwords(std::istream& stopwords) {
    std::set<std::string> result;
    std::transform(std::istream_iterator<std::string>{stopwords},
                   std::istream_iterator<std::string>{},
                   std::inserter(result, result.end()), to_lowercase);
    return result;
}