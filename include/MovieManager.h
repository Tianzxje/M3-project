#ifndef MOVIE_MANAGER_H
#define MOVIE_MANAGER_H

#include <vector>
#include <string>
#include "Movie.h"
#include "BaseManager.h"

class MovieManager : public BaseManager {
private:
    std::vector<Movie> movies;

public:
    void addMovie(const Movie& movie);

    void printAll() const;

    Movie* findById(int id);

    std::vector<Movie> searchByTitle(
        const std::string& keyword
    ) const;

    const std::vector<Movie>& getMovies() const;

    void loadFromFile(const std::string& filename) override;

    void saveToFile(const std::string& filename) const override;

    int size() const override;
};

#endif