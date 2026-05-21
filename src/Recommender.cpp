#include "Recommender.h"
#include "SimilarityCalculator.h"
#include <algorithm>

Recommender::Recommender(
    MovieManager& movieManager,
    UserManager& userManager,
    RatingManager& ratingManager
)
    : movieManager(movieManager),
      userManager(userManager),
      ratingManager(ratingManager) {}

std::vector<Movie> Recommender::recommend(
    int targetUserId,
    int topN
) {

    std::vector<Movie> recommendations;

    std::vector<Rating> targetRatings =
        ratingManager.findByUser(targetUserId);

    if (targetRatings.empty()) {
        return recommendations;
    }

    int bestUserId = -1;
    int bestSimilarity = -101;

    std::vector<int> allUsers =
        ratingManager.getAllUserIds();

    for (int otherId : allUsers) {

        if (otherId == targetUserId) {
            continue;
        }

        std::vector<Rating> otherRatings =
            ratingManager.findByUser(otherId);

        int similarity =
            SimilarityCalculator::calculate(
                targetRatings,
                otherRatings
            );

        if (similarity > bestSimilarity) {
            bestSimilarity = similarity;
            bestUserId = otherId;
        }
    }

    if (bestUserId == -1) {
        return recommendations;
    }

    std::vector<Rating> bestRatings =
        ratingManager.findByUser(bestUserId);

    for (const Rating& rating : bestRatings) {

        bool alreadyWatched = false;

        for (const Rating& target : targetRatings) {

            if (target.getMovieId()
                == rating.getMovieId()) {

                alreadyWatched = true;
                break;
            }
        }

        if (!alreadyWatched
            && rating.getScore() >= 4) {

            Movie* movie =
                movieManager.findById(
                    rating.getMovieId()
                );

            if (movie != nullptr) {
                recommendations.push_back(*movie);
            }
        }

        if ((int)recommendations.size() >= topN) {
            break;
        }
    }

    return recommendations;
}