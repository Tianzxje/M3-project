#include "Rating.h"

Rating::Rating()
    : userId(0), movieId(0), score(0) {}

Rating::Rating(
    int userId,
    int movieId,
    int score
)
    : userId(userId), movieId(movieId), score(score) {}

int Rating::getUserId() const {
    return userId;
}

int Rating::getMovieId() const {
    return movieId;
}

int Rating::getScore() const {
    return score;
}

std::ostream& operator<<(std::ostream& os, const Rating& rating) {
    os << "User "
       << rating.userId
       << " -> Movie "
       << rating.movieId
       << " : "
       << rating.score;

    return os;
}