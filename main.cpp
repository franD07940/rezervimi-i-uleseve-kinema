#include <array>
#include <cctype>
#include <iostream>
#include <limits>
#include <string>

namespace {
constexpr int kRows = 5;
constexpr int kSeatsPerRow = 8;
using Hall = std::array<std::array<bool, kSeatsPerRow>, kRows>;

void printHeader() {
    std::cout << "\n========================================\n"
              << "       KINEMA - REZERVIMI I ULSEVE\n"
              << "========================================\n";
}

void showHall(const Hall& hall) {
    std::cout << "\n                 EKRANI\n"
              << "        ------------------------\n\n"
              << "       ";
    for (int seat = 1; seat <= kSeatsPerRow; ++seat) {
        std::cout << seat << "   ";
    }
    std::cout << "\n";

        for (int row = 0; row < kRows; ++row) {
        std::cout << "Rreshti " << static_cast<char>('A' + row) << "  ";
        for (int seat = 0; seat < kSeatsPerRow; ++seat) {
            std::cout << "[ " << (hall[row][seat] ? 'X' : 'O') << " ] ";
        }
        std::cout << "\n";
    }

    int reserved = 0;
    for (const auto& row : hall) {
        for (bool seat : row) {
            reserved += seat ? 1 : 0;
        }
    }
    std::cout << "\nO = e lire    X = e rezervuar\n"
              << "Ulse te rezervuara: " << reserved << "/"
              << kRows * kSeatsPerRow << "\n";
}

bool readSeat(int& row, int& seat) {
    std::string input;
    std::cout << "Shkruani ulësen (p.sh. B4): ";
    if (!std::getline(std::cin, input)) {
        return false;
    }
    if (input.size() != 2) {
        std::cout << "Formati nuk eshte i sakte. Perdorni A1 deri E8.\n";
        return true;
    }

    const char rowLetter = static_cast<char>(std::toupper(
        static_cast<unsigned char>(input[0])));
    if (rowLetter < 'A' || rowLetter >= 'A' + kRows ||
        !std::isdigit(static_cast<unsigned char>(input[1]))) {
        std::cout << "Ulësja nuk ekziston. Perdorni A1 deri E8.\n";
        return true;
    }

    row = rowLetter - 'A';
    seat = input[1] - '1';
    if (row < 0 || row >= kRows || seat < 0 || seat >= kSeatsPerRow) {
        std::cout << "Numri i uleses duhet te jete nga 1 deri ne 8.\n";
    }
    return true;
}

void reserveSeat(Hall& hall) {
    int row = -1;
    int seat = 0;
    if (!readSeat(row, seat)) {
        return;
    }
    if (row < 0 || row >= kRows || seat < 0 || seat >= kSeatsPerRow) {
        return;
    }
    if (hall[row][seat]) {
        std::cout << "Kjo ulëse eshte tashme e rezervuar.\n";
        return;
    }
    hall[row][seat] = true;
    std::cout << "Rezervimi u krye me sukses: "
              << static_cast<char>('A' + row) << seat + 1 << ".\n";
}

void cancelReservation(Hall& hall) {
    int row = -1;
    int seat = 0;
    if (!readSeat(row, seat)) {
        return;
    }
    if (row < 0 || row >= kRows || seat < 0 || seat >= kSeatsPerRow) {
        return;
    }
    if (!hall[row][seat]) {
        std::cout << "Kjo ulëse nuk ka rezervim aktiv.\n";
        return;
    }
    hall[row][seat] = false;
    std::cout << "Rezervimi u anulua: "
              << static_cast<char>('A' + row) << seat + 1 << ".\n";
}

int readMenuChoice() {
    std::string input;
    std::cout << "\n1. Shfaq harten e salles\n"
              << "2. Rezervo nje ulëse\n"
              << "3. Anulo nje rezervim\n"
              << "0. Dil nga programi\n"
              << "Zgjedhja juaj: ";
    if (!std::getline(std::cin, input)) {
        return 0;
    }
    if (input.size() != 1 || input[0] < '0' || input[0] > '3') {
        return -1;
    }
    return input[0] - '0';
}
} // namespace

int main() {
    Hall hall{};
    printHeader();

    while (true) {
        const int choice = readMenuChoice();
        switch (choice) {
        case 1:
            showHall(hall);
            break;
        case 2:
            reserveSeat(hall);
            break;
        case 3:
            cancelReservation(hall);
            break;
        case 0:
            std::cout << "Faleminderit qe perdoret sistemi i kinema!\n";
            return 0;
        default:
            std::cout << "Zgjedhje e pavlefshme. Ju lutem provoni perseri.\n";
            break;
        }
    }
}