#ifndef RATING_H
#define RATING_H

#include <iostream>

class Rating {
private:
    int userId;
    int movieId;
    int score;

public:
    Rating();

    Rating(
        int userId,
        int movieId,
        int score
    );

    int getUserId() const;
    int getMovieId() const;
    int getScore() const;

    friend std::ostream& operator<<(
        std::ostream& os,
        const Rating& rating
    );
};

#endif