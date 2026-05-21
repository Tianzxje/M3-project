#ifndef MOVIE_H
#define MOVIE_H

#include <iostream>
#include <string>

class Movie {
private:
    int id;
    std::string title;
    int year;
    double rating;

public:
    Movie();

    Movie(
        int id,
        const std::string& title,
        int year,
        double rating
    );

    int getId() const;
    std::string getTitle() const;
    int getYear() const;
    double getRating() const;

    void setTitle(const std::string& title);
    void setYear(int year);
    void setRating(double rating);

    friend std::ostream& operator<<(
        std::ostream& os,
        const Movie& movie
    );
};

#endif