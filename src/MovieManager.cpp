#include "MovieManager.h"
#include <iostream>
#include <fstream>
#include <sstream>

void MovieManager::addMovie(const Movie& movie) {
    movies.push_back(movie);
}

void MovieManager::printAll() const {
    for (const Movie& movie : movies) {
        std::cout << movie << std::endl;
    }
}

Movie* MovieManager::findById(int id) {
    for (Movie& movie : movies) {
        if (movie.getId() == id) {
            return &movie;
        }
    }

    return nullptr;
}

std::vector<Movie> MovieManager::searchByTitle(
    const std::string& keyword
) const {
    std::vector<Movie> result;

    for (const Movie& movie : movies) {
        if (movie.getTitle().find(keyword)
            != std::string::npos) {
            result.push_back(movie);
        }
    }

    return result;
}

const std::vector<Movie>& MovieManager::getMovies() const {
    return movies;
}

void MovieManager::loadFromFile(
    const std::string& filename
) {
    movies.clear();

    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Cannot open "
                  << filename
                  << std::endl;
        return;
    }

    std::string line;

    getline(file, line);

    while (getline(file, line)) {

        std::stringstream ss(line);
        std::string token;

        getline(ss, token, ',');
        int id = stoi(token);

        getline(ss, token, ',');
        std::string title = token;

        getline(ss, token, ',');
        int year = stoi(token);

        getline(ss, token, ',');
        double rating = stod(token);

        movies.push_back(
            Movie(id, title, year, rating)
        );
    }

    file.close();
}

void MovieManager::saveToFile(
    const std::string& filename
) const {

    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Cannot save "
                  << filename
                  << std::endl;
        return;
    }

    file << "id,title,year,rating" << std::endl;

    for (const Movie& movie : movies) {

        file << movie.getId() << ","
             << movie.getTitle() << ","
             << movie.getYear() << ","
             << movie.getRating()
             << std::endl;
    }

    file.close();
}

int MovieManager::size() const {
    return movies.size();
}