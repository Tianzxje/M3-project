#include "RatingManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

void RatingManager::addRating(const Rating& rating) {
    ratings.push_back(rating);
}

void RatingManager::printAll() const {
    for (const Rating& rating : ratings) {
        std::cout << rating << std::endl;
    }
}

std::vector<Rating> RatingManager::findByUser(int userId) const {

    std::vector<Rating> result;

    for (const Rating& rating : ratings) {

        if (rating.getUserId() == userId) {
            result.push_back(rating);
        }
    }

    return result;
}

std::vector<Rating> RatingManager::findByMovie(int movieId) const {

    std::vector<Rating> result;

    for (const Rating& rating : ratings) {

        if (rating.getMovieId() == movieId) {
            result.push_back(rating);
        }
    }

    return result;
}

std::vector<int> RatingManager::getAllUserIds() const {

    std::vector<int> ids;

    for (const Rating& rating : ratings) {

        int userId = rating.getUserId();

        if (std::find(ids.begin(), ids.end(), userId)
            == ids.end()) {
            ids.push_back(userId);
        }
    }

    return ids;
}

const std::vector<Rating>& RatingManager::getRatings() const {
    return ratings;
}


void RatingManager::loadFromFile(
    const std::string& filename
) {

    ratings.clear();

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
        int userId = stoi(token);

        getline(ss, token, ',');
        int movieId = stoi(token);

        getline(ss, token, ',');
        int score = stoi(token);

        ratings.push_back(
            Rating(userId, movieId, score)
        );
    }

    file.close();
}

void RatingManager::saveToFile(
    const std::string& filename
) const {

    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Cannot save "
                  << filename
                  << std::endl;
        return;
    }

    file << "userId,movieId,score" << std::endl;

    for (const Rating& rating : ratings) {

        file << rating.getUserId() << ","
             << rating.getMovieId() << ","
             << rating.getScore()
             << std::endl;
    }

    file.close();
}

int RatingManager::size() const {
    return ratings.size();
}