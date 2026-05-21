#include "Movie.h"

Movie::Movie()
    : id(0), title(""), year(0), rating(0.0) {}

Movie::Movie(
    int id,
    const std::string& title,
    int year,
    double rating
)
    : id(id), title(title), year(year), rating(rating) {}

int Movie::getId() const {
    return id;
}

std::string Movie::getTitle() const {
    return title;
}

int Movie::getYear() const {
    return year;
}

double Movie::getRating() const {
    return rating;
}

void Movie::setTitle(const std::string& title) {
    this->title = title;
}

void Movie::setYear(int year) {
    this->year = year;
}

void Movie::setRating(double rating) {
    this->rating = rating;
}

std::ostream& operator<<(std::ostream& os, const Movie& movie) {
    os << "["
       << movie.id
       << "] "
       << movie.title
       << " ("
       << movie.year
       << ") ★"
       << movie.rating;

    return os;
}