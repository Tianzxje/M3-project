#ifndef RATING_MANAGER_H
#define RATING_MANAGER_H

#include <vector>
#include <string>
#include "Rating.h"
#include "BaseManager.h"

class RatingManager : public BaseManager {
private:
    std::vector<Rating> ratings;

public:
    void addRating(const Rating& rating);

    void printAll() const;

    std::vector<Rating> findByUser(int userId) const;

    std::vector<Rating> findByMovie(int movieId) const;

    std::vector<int> getAllUserIds() const;

    const std::vector<Rating>& getRatings() const;

    void loadFromFile(const std::string& filename) override;

    void saveToFile(const std::string& filename) const override;

    int size() const override;
};

#endif