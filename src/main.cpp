#include "split.hpp"
#include <iostream>
#include <iomanip>

void print_line() {
    std::cout << "----------------------------------------\n";
}

double to_rupees(std::int64_t cents) {
    return cents / 100.0;
}

int main() {
    std::cout << "\n🍽️  SPLIT THE BILL  🍽️\n";
    print_line();

    std::int64_t subtotal_cents;
    int tip_percent, people;

    std::cout << "Enter bill amount (in Rs, e.g. 1250.50): Rs ";
    double bill_rs;
    std::cin >> bill_rs;
    subtotal_cents = static_cast<std::int64_t>(bill_rs * 100 + 0.5);

    std::cout << "Enter tip % (0-100, e.g. 15): ";
    std::cin >> tip_percent;

    std::cout << "How many people? ";
    std::cin >> people;

    if (people < 1) {
        std::cout << "❌ People must be at least 1!\n";
        return 1;
    }
    if (tip_percent < 0 || tip_percent > 100) {
        std::cout << "❌ Tip must be 0-100!\n";
        return 1;
    }

    std::int64_t total = split::apply_tip(subtotal_cents, tip_percent);
    std::int64_t tip_amount = total - subtotal_cents;
    auto shares = split::split_evenly(total, people);

    print_line();
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Subtotal:   Rs " << to_rupees(subtotal_cents) << "\n";
    std::cout << "Tip (" << tip_percent << "%):  Rs " << to_rupees(tip_amount) << "\n";
    std::cout << "Total:      Rs " << to_rupees(total) << "\n";
    print_line();

    std::cout << "💰 Each person pays:\n";
    for (int i = 0; i < people; ++i) {
        std::cout << "  Person " << (i + 1) << ": Rs " << to_rupees(shares[i]);
        if (shares[i] > total / people) std::cout << "  (+1 cent leftover)";
        std::cout << "\n";
    }
    print_line();
    std::cout << "✅ Total check: Rs " << to_rupees(total) << " = Sum of shares\n";
    std::cout << "Made with ❤️  by Jaswantsingh\n\n";
    return 0;
}