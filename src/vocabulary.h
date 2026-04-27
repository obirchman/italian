#pragma once
#include <string>
#include <vector>

enum class Category {
    Greetings,
    Numbers,
    Colors,
    Food,
    Animals,
    Travel,
    Family,
    Time,
};

inline const char* category_name(Category c) {
    switch (c) {
        case Category::Greetings: return "Greetings";
        case Category::Numbers:   return "Numbers";
        case Category::Colors:    return "Colors";
        case Category::Food:      return "Food";
        case Category::Animals:   return "Animals";
        case Category::Travel:    return "Travel";
        case Category::Family:    return "Family";
        case Category::Time:      return "Time";
    }
    return "Unknown";
}

struct Word {
    std::string italian;
    std::string english;
    Category    category;
};

inline std::vector<Word> all_words() {
    return {
        // Greetings
        {"Ciao",            "Hello / Bye",      Category::Greetings},
        {"Buongiorno",      "Good morning",     Category::Greetings},
        {"Buonasera",       "Good evening",     Category::Greetings},
        {"Arrivederci",     "Goodbye",          Category::Greetings},
        {"Per favore",      "Please",           Category::Greetings},
        {"Grazie",          "Thank you",        Category::Greetings},
        {"Prego",           "You're welcome",   Category::Greetings},
        {"Scusi",           "Excuse me",        Category::Greetings},

        // Numbers
        {"Uno",             "One",              Category::Numbers},
        {"Due",             "Two",              Category::Numbers},
        {"Tre",             "Three",            Category::Numbers},
        {"Quattro",         "Four",             Category::Numbers},
        {"Cinque",          "Five",             Category::Numbers},
        {"Sei",             "Six",              Category::Numbers},
        {"Sette",           "Seven",            Category::Numbers},
        {"Otto",            "Eight",            Category::Numbers},
        {"Nove",            "Nine",             Category::Numbers},
        {"Dieci",           "Ten",              Category::Numbers},

        // Colors
        {"Rosso",           "Red",              Category::Colors},
        {"Blu",             "Blue",             Category::Colors},
        {"Verde",           "Green",            Category::Colors},
        {"Giallo",          "Yellow",           Category::Colors},
        {"Bianco",          "White",            Category::Colors},
        {"Nero",            "Black",            Category::Colors},
        {"Arancione",       "Orange",           Category::Colors},
        {"Viola",           "Purple",           Category::Colors},

        // Food
        {"Pane",            "Bread",            Category::Food},
        {"Acqua",           "Water",            Category::Food},
        {"Vino",            "Wine",             Category::Food},
        {"Formaggio",       "Cheese",           Category::Food},
        {"Pasta",           "Pasta",            Category::Food},
        {"Pizza",           "Pizza",            Category::Food},
        {"Carne",           "Meat",             Category::Food},
        {"Pesce",           "Fish",             Category::Food},
        {"Frutta",          "Fruit",            Category::Food},
        {"Verdura",         "Vegetable",        Category::Food},

        // Animals
        {"Cane",            "Dog",              Category::Animals},
        {"Gatto",           "Cat",              Category::Animals},
        {"Uccello",         "Bird",             Category::Animals},
        {"Pesce",           "Fish",             Category::Animals},
        {"Cavallo",         "Horse",            Category::Animals},
        {"Mucca",           "Cow",              Category::Animals},
        {"Pecora",          "Sheep",            Category::Animals},
        {"Maiale",          "Pig",              Category::Animals},

        // Travel
        {"Aeroporto",       "Airport",          Category::Travel},
        {"Stazione",        "Station",          Category::Travel},
        {"Albergo",         "Hotel",            Category::Travel},
        {"Biglietto",       "Ticket",           Category::Travel},
        {"Passaporto",      "Passport",         Category::Travel},
        {"Valigia",         "Suitcase",         Category::Travel},
        {"Treno",           "Train",            Category::Travel},
        {"Autobus",         "Bus",              Category::Travel},

        // Family
        {"Madre",           "Mother",           Category::Family},
        {"Padre",           "Father",           Category::Family},
        {"Figlio",          "Son",              Category::Family},
        {"Figlia",          "Daughter",         Category::Family},
        {"Fratello",        "Brother",          Category::Family},
        {"Sorella",         "Sister",           Category::Family},
        {"Nonno",           "Grandfather",      Category::Family},
        {"Nonna",           "Grandmother",      Category::Family},

        // Time
        {"Oggi",            "Today",            Category::Time},
        {"Ieri",            "Yesterday",        Category::Time},
        {"Domani",          "Tomorrow",         Category::Time},
        {"Mattina",         "Morning",          Category::Time},
        {"Pomeriggio",      "Afternoon",        Category::Time},
        {"Sera",            "Evening",          Category::Time},
        {"Notte",           "Night",            Category::Time},
        {"Settimana",       "Week",             Category::Time},
    };
}
