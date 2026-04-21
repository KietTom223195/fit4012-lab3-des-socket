#include <algorithm>
#include <bitset>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

static const int BLOCK_SIZE = 64;

string convert_decimal_to_binary(int decimal) {
    return bitset<4>(decimal).to_string();
}

int convert_binary_to_decimal(const string& binary) {
    return stoi(binary, nullptr, 2);
}

string Xor(const string& a, const string& b) {
    if (a.size() != b.size()) {
        throw invalid_argument("Hai chuoi XOR phai co cung do dai.");
    }

    string result;
    result.reserve(a.size());
    for (size_t i = 0; i < a.size(); i++) {
        result += (a[i] != b[i]) ? '1' : '0';
    }
    return result;
}

bool is_binary_string(const string& value) {
    return !value.empty() && all_of(value.begin(), value.end(), [](char c) {
        return c == '0' || c == '1';
    });
}

void require_binary(const string& value, const string& label) {
    if (!is_binary_string(value)) {
        throw invalid_argument(label + " chi duoc gom cac bit 0 va 1.");
    }
}

void require_key_64_bits(const string& key, const string& label) {
    require_binary(key, label);
    if (key.size() != BLOCK_SIZE) {
        throw invalid_argument(label + " phai dai dung 64 bit.");
    }
}

string pad_zero_to_64_bits(const string& bits) {
    require_binary(bits, "Plaintext");
    string padded = bits;
    size_t remainder = padded.size() % BLOCK_SIZE;
    if (remainder != 0) {
        padded.append(BLOCK_SIZE - remainder, '0');
    }
    return padded;
}

vector<string> split_blocks_64(const string& bits) {
    if (bits.size() % BLOCK_SIZE != 0) {
        throw invalid_argument("Du lieu phai co do dai la boi so cua 64 bit.");
    }

    vector<string> blocks;
    for (size_t i = 0; i < bits.size(); i += BLOCK_SIZE) {
        blocks.push_back(bits.substr(i, BLOCK_SIZE));
    }
    return blocks;
}

string join_blocks(const vector<string>& blocks) {
    string output;
    for (const string& block : blocks) {
        output += block;
    }
    return output;
}

string initial_permutation(const string& input) {
    const int initial_permutation_table[64] = {
        58, 50, 42, 34, 26, 18, 10, 2,
        60, 52, 44, 36, 28, 20, 12, 4,
        62, 54, 46, 38, 30, 22, 14, 6,
        64, 56, 48, 40, 32, 24, 16, 8,
        57, 49, 41, 33, 25, 17, 9, 1,
        59, 51, 43, 35, 27, 19, 11, 3,
        61, 53, 45, 37, 29, 21, 13, 5,
        63, 55, 47, 39, 31, 23, 15, 7
    };

    string permuted;
    permuted.reserve(64);
    for (int i = 0; i < 64; i++) {
        permuted += input[initial_permutation_table[i] - 1];
    }
    return permuted;
}

string inverse_initial_permutation(const string& input) {
    const int inverse_permutation[64] = {
        40, 8, 48, 16, 56, 24, 64, 32,
        39, 7, 47, 15, 55, 23, 63, 31,
        38, 6, 46, 14, 54, 22, 62, 30,
        37, 5, 45, 13, 53, 21, 61, 29,
        36, 4, 44, 12, 52, 20, 60, 28,
        35, 3, 43, 11, 51, 19, 59, 27,
        34, 2, 42, 10, 50, 18, 58, 26,
        33, 1, 41, 9, 49, 17, 57, 25
    };

    string permuted;
    permuted.reserve(64);
    for (int i = 0; i < 64; i++) {
        permuted += input[inverse_permutation[i] - 1];
    }
    return permuted;
}

class KeyGenerator {
private:
    string key;
    vector<string> round_keys;

    const int pc1[56] = {
        57, 49, 41, 33, 25, 17, 9,
        1, 58, 50, 42, 34, 26, 18,
        10, 2, 59, 51, 43, 35, 27,
        19, 11, 3, 60, 52, 44, 36,
        63, 55, 47, 39, 31, 23, 15,
        7, 62, 54, 46, 38, 30, 22,
        14, 6, 61, 53, 45, 37, 29,
        21, 13, 5, 28, 20, 12, 4
    };

    const int pc2[48] = {
        14, 17, 11, 24, 1, 5,
        3, 28, 15, 6, 21, 10,
        23, 19, 12, 4, 26, 8,
        16, 7, 27, 20, 13, 2,
        41, 52, 31, 37, 47, 55,
        30, 40, 51, 45, 33, 48,
        44, 49, 39, 56, 34, 53,
        46, 42, 50, 36, 29, 32
    };

    string shift_left_once(const string& key_chunk) {
        return key_chunk.substr(1) + key_chunk[0];
    }

    string shift_left_twice(string key_chunk) {
        key_chunk = shift_left_once(key_chunk);
        return shift_left_once(key_chunk);
    }

public:
    explicit KeyGenerator(const string& input_key) : key(input_key) {
        require_key_64_bits(input_key, "Key");
    }

    void generate_round_keys() {
        round_keys.clear();

        string permuted_key;
        permuted_key.reserve(56);
        for (int i = 0; i < 56; ++i) {
            permuted_key += key[pc1[i] - 1];
        }

        string left = permuted_key.substr(0, 28);
        string right = permuted_key.substr(28, 28);

        for (int i = 0; i < 16; ++i) {
            if (i == 0 || i == 1 || i == 8 || i == 15) {
                left = shift_left_once(left);
                right = shift_left_once(right);
            } else {
                left = shift_left_twice(left);
                right = shift_left_twice(right);
            }

            string combined_key = left + right;
            string round_key;
            round_key.reserve(48);
            for (int j = 0; j < 48; ++j) {
                round_key += combined_key[pc2[j] - 1];
            }
            round_keys.push_back(round_key);
        }
    }

    const vector<string>& get_round_keys() const {
        return round_keys;
    }
};

class DES {
private:
    const int expansion_table[48] = {
        32, 1, 2, 3, 4, 5, 4, 5,
        6, 7, 8, 9, 8, 9, 10, 11,
        12, 13, 12, 13, 14, 15, 16, 17,
        16, 17, 18, 19, 20, 21, 20, 21,
        22, 23, 24, 25, 24, 25, 26, 27,
        28, 29, 28, 29, 30, 31, 32, 1
    };

    const int permutation_tab[32] = {
        16, 7, 20, 21, 29, 12, 28, 17,
        1, 15, 23, 26, 5, 18, 31, 10,
        2, 8, 24, 14, 32, 27, 3, 9,
        19, 13, 30, 6, 22, 11, 4, 25
    };

    const int substitution_boxes[8][4][16] = {
        {
            {14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7},
            {0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8},
            {4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0},
            {15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13}
        },
        {
            {15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10},
            {3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5},
            {0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15},
            {13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9}
        },
        {
            {10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8},
            {13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1},
            {13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7},
            {1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12}
        },
        {
            {7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15},
            {13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9},
            {10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4},
            {3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14}
        },
        {
            {2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9},
            {14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6},
            {4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14},
            {11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3}
        },
        {
            {12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11},
            {10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8},
            {9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6},
            {4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13}
        },
        {
            {4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1},
            {13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6},
            {1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2},
            {6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12}
        },
        {
            {13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7},
            {1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2},
            {7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8},
            {2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11}
        }
    };

    vector<string> round_keys;

    string feistel_function(const string& right, const string& round_key) const {
        string right_expanded;
        right_expanded.reserve(48);
        for (int j = 0; j < 48; j++) {
            right_expanded += right[expansion_table[j] - 1];
        }

        string xored = Xor(round_key, right_expanded);
        string substituted;
        substituted.reserve(32);

        for (int j = 0; j < 8; j++) {
            string row_bits = xored.substr(j * 6, 1) + xored.substr(j * 6 + 5, 1);
            int row = convert_binary_to_decimal(row_bits);
            string col_bits = xored.substr(j * 6 + 1, 4);
            int col = convert_binary_to_decimal(col_bits);
            int value = substitution_boxes[j][row][col];
            substituted += convert_decimal_to_binary(value);
        }

        string permuted;
        permuted.reserve(32);
        for (int j = 0; j < 32; j++) {
            permuted += substituted[permutation_tab[j] - 1];
        }
        return permuted;
    }

    string process_block(const string& input, vector<string> keys) const {
        if (input.size() != BLOCK_SIZE) {
            throw invalid_argument("Moi block DES phai dai dung 64 bit.");
        }
        require_binary(input, "Block");

        string permuted = initial_permutation(input);
        string left = permuted.substr(0, 32);
        string right = permuted.substr(32, 32);

        for (int i = 0; i < 16; i++) {
            string f_output = feistel_function(right, keys[i]);
            string new_right = Xor(f_output, left);
            left = right;
            right = new_right;
        }

        return inverse_initial_permutation(right + left);
    }

public:
    explicit DES(const vector<string>& keys) : round_keys(keys) {
        if (round_keys.size() != 16) {
            throw invalid_argument("DES can dung dung 16 round keys.");
        }
    }

    string encrypt_block(const string& input) const {
        return process_block(input, round_keys);
    }

    string decrypt_block(const string& input) const {
        vector<string> reversed_keys = round_keys;
        reverse(reversed_keys.begin(), reversed_keys.end());
        return process_block(input, reversed_keys);
    }
};

vector<string> generate_round_keys_for_key(const string& key) {
    KeyGenerator keygen(key);
    keygen.generate_round_keys();
    return keygen.get_round_keys();
}

string des_encrypt_bits(const string& plaintext_bits, const string& key) {
    string padded_plaintext = pad_zero_to_64_bits(plaintext_bits);
    DES des(generate_round_keys_for_key(key));

    vector<string> cipher_blocks;
    for (const string& block : split_blocks_64(padded_plaintext)) {
        cipher_blocks.push_back(des.encrypt_block(block));
    }
    return join_blocks(cipher_blocks);
}

string des_decrypt_bits(const string& ciphertext_bits, const string& key) {
    require_binary(ciphertext_bits, "Ciphertext");
    DES des(generate_round_keys_for_key(key));

    vector<string> plain_blocks;
    for (const string& block : split_blocks_64(ciphertext_bits)) {
        plain_blocks.push_back(des.decrypt_block(block));
    }
    return join_blocks(plain_blocks);
}

string triple_des_encrypt_bits(
    const string& plaintext_bits,
    const string& key1,
    const string& key2,
    const string& key3
) {
    string padded_plaintext = pad_zero_to_64_bits(plaintext_bits);
    DES des1(generate_round_keys_for_key(key1));
    DES des2(generate_round_keys_for_key(key2));
    DES des3(generate_round_keys_for_key(key3));

    vector<string> cipher_blocks;
    for (const string& block : split_blocks_64(padded_plaintext)) {
        string step1 = des1.encrypt_block(block);
        string step2 = des2.decrypt_block(step1);
        string step3 = des3.encrypt_block(step2);
        cipher_blocks.push_back(step3);
    }
    return join_blocks(cipher_blocks);
}

string triple_des_decrypt_bits(
    const string& ciphertext_bits,
    const string& key1,
    const string& key2,
    const string& key3
) {
    require_binary(ciphertext_bits, "Ciphertext");
    DES des1(generate_round_keys_for_key(key1));
    DES des2(generate_round_keys_for_key(key2));
    DES des3(generate_round_keys_for_key(key3));

    vector<string> plain_blocks;
    for (const string& block : split_blocks_64(ciphertext_bits)) {
        string step1 = des3.decrypt_block(block);
        string step2 = des2.encrypt_block(step1);
        string step3 = des1.decrypt_block(step2);
        plain_blocks.push_back(step3);
    }
    return join_blocks(plain_blocks);
}

void print_des_process_summary() {
    cout << "\nQ1 - Quy trinh DES trong chuong trinh:\n";
    cout << "1. Kiem tra plaintext/key o dang chuoi bit.\n";
    cout << "2. Padding plaintext bang bit 0 neu block cuoi chua du 64 bit.\n";
    cout << "3. Sinh 16 khoa vong tu khoa 64 bit bang PC1, dich trai, PC2.\n";
    cout << "4. Moi block 64 bit di qua IP, tach L/R 32 bit.\n";
    cout << "5. Chay 16 vong Feistel: Expand R, XOR round key, S-box, P-box, XOR voi L, swap.\n";
    cout << "6. Ghep R16 + L16, ap dung IP^-1 de tao ciphertext.\n";
    cout << "7. Giai ma DES dung cung cau truc nhung dao nguoc thu tu 16 round keys.\n";
}

string read_line(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

void run_des_demo() {
    string plaintext = read_line("Nhap plaintext bit (co the dai hon 64 bit): ");
    string key = read_line("Nhap DES key 64 bit: ");

    string padded = pad_zero_to_64_bits(plaintext);
    string ciphertext = des_encrypt_bits(plaintext, key);
    string decrypted = des_decrypt_bits(ciphertext, key);

    cout << "\nPlaintext sau padding: " << padded << '\n';
    cout << "Ciphertext DES:        " << ciphertext << '\n';
    cout << "Decrypt DES:           " << decrypted << '\n';
}

void run_triple_des_demo() {
    string plaintext = read_line("Nhap plaintext bit (co the dai hon 64 bit): ");
    string key1 = read_line("Nhap K1 64 bit: ");
    string key2 = read_line("Nhap K2 64 bit: ");
    string key3 = read_line("Nhap K3 64 bit: ");

    string padded = pad_zero_to_64_bits(plaintext);
    string ciphertext = triple_des_encrypt_bits(plaintext, key1, key2, key3);
    string decrypted = triple_des_decrypt_bits(ciphertext, key1, key2, key3);

    cout << "\nPlaintext sau padding: " << padded << '\n';
    cout << "Ciphertext TripleDES:  " << ciphertext << '\n';
    cout << "Decrypt TripleDES:     " << decrypted << '\n';
}

void run_known_des_example() {
    string plaintext = "0001001000110100010101100111100010011010101111001101111011110001";
    string key = "0001001100110100010101110111100110011011101111001101111111110001";

    string ciphertext = des_encrypt_bits(plaintext, key);
    string decrypted = des_decrypt_bits(ciphertext, key);

    cout << "\nVi du DES trong de bai:\n";
    cout << "Plaintext:  " << plaintext << '\n';
    cout << "Key:        " << key << '\n';
    cout << "Ciphertext: " << ciphertext << '\n';
    cout << "Decrypt:    " << decrypted << '\n';
}

int main() {
    cout << "FIT4012 - Lab 4: DES va TripleDES\n";

    while (true) {
        cout << "\n===== MENU =====\n";
        cout << "1. Phan tich quy trinh DES (Q1)\n";
        cout << "2. Chay vi du DES co san trong de\n";
        cout << "3. Ma hoa va giai ma DES nhap tu ban phim (Q2, Q3)\n";
        cout << "4. Ma hoa va giai ma TripleDES E-D-E (Q4)\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";

        string choice;
        if (!getline(cin, choice)) {
            cout << "\nKet thuc chuong trinh.\n";
            break;
        }

        try {
            if (choice == "1") {
                print_des_process_summary();
            } else if (choice == "2") {
                run_known_des_example();
            } else if (choice == "3") {
                run_des_demo();
            } else if (choice == "4") {
                run_triple_des_demo();
            } else if (choice == "0") {
                break;
            } else {
                cout << "Lua chon khong hop le.\n";
            }
        } catch (const exception& ex) {
            cout << "Loi: " << ex.what() << '\n';
        }
    }

    return 0;
}
