#pragma once
#include "vocabulary.h"
#include <algorithm>
#include <random>
#include <vector>
#include <optional>

static constexpr int NUM_CHOICES = 4;

struct Choice {
    std::string text;
    bool        correct;
};

enum class AnswerState { Pending, Correct, Wrong };

struct GameState {
    std::vector<Word> deck;
    int               deck_index   = 0;
    int               score        = 0;
    int               streak       = 0;
    int               best_streak  = 0;
    int               total        = 0;
    AnswerState       answer_state = AnswerState::Pending;
    int               chosen_index = -1;

    std::vector<Choice>     choices;
    std::mt19937            rng;
    std::optional<Category> filter; // nullopt = all categories

    explicit GameState(unsigned seed = std::random_device{}())
        : rng(seed) {
        rebuild_deck();
    }

    void rebuild_deck() {
        const auto all = all_words();
        deck.clear();
        for (const auto& w : all) {
            if (!filter || w.category == *filter)
                deck.push_back(w);
        }
        std::shuffle(deck.begin(), deck.end(), rng);
        deck_index   = 0;
        score        = 0;
        streak       = 0;
        best_streak  = 0;
        total        = 0;
        answer_state = AnswerState::Pending;
        chosen_index = -1;
        if (!deck.empty()) build_choices();
    }

    const Word& current_word() const { return deck[deck_index]; }

    bool is_finished() const { return deck_index >= (int)deck.size(); }

    void build_choices() {
        const auto all = all_words();
        const auto& correct = current_word();

        // Pool of wrong answers (different english meaning)
        std::vector<std::string> pool;
        for (const auto& w : all) {
            if (w.english != correct.english)
                pool.push_back(w.english);
        }
        std::shuffle(pool.begin(), pool.end(), rng);

        choices.clear();
        choices.push_back({correct.english, true});
        for (int i = 0; i < NUM_CHOICES - 1 && i < (int)pool.size(); ++i)
            choices.push_back({pool[i], false});

        std::shuffle(choices.begin(), choices.end(), rng);
    }

    void select(int index) {
        if (answer_state != AnswerState::Pending) return;
        chosen_index = index;
        if (choices[index].correct) {
            answer_state = AnswerState::Correct;
            ++score;
            ++streak;
            if (streak > best_streak) best_streak = streak;
        } else {
            answer_state = AnswerState::Wrong;
            streak = 0;
        }
        ++total;
    }

    void advance() {
        ++deck_index;
        answer_state = AnswerState::Pending;
        chosen_index = -1;
        if (!is_finished()) build_choices();
    }
};
