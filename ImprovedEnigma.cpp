#include <iostream>
#include <cmath>
#include <iomanip>

class Rotor;
class Reflector;
int my_cast(char c);
std::string encode_decode (const std::string& str, Rotor& rotor1, Rotor& rotor2, Rotor& rotor3, Reflector& reflector);
char encode_decode_char (char c, Rotor& rotor1, Rotor& rotor2, Rotor& rotor3, Reflector& reflector);


/*
Class Rotor takes 4 arguments: a string of length 26 (ordering of encoding key), an int (initial offset), and 2 pointers to Rotors (next rotor in sequence and previous rotor in sequence).
The Rotor at the beginning of the machine will have nullptr for prev_rotor.
The Rotor at the second-to-last position will have a Reflector as next_rotor.
 */
class Rotor {
public:
    std::string my_str;
    std::string switch_str = "++++++++++++++++++++++++++";
    int curr_rotation;
    
    Rotor* next_rotor;
    Rotor* prev_rotor;
    
    bool initialized = false;


    Rotor(){
    }
    
    Rotor(std::string _my_str, int _curr_rotation, Rotor& _next_rotor) : my_str(_my_str), curr_rotation(_curr_rotation), next_rotor(&_next_rotor), prev_rotor(nullptr) {
        rotate(curr_rotation);
        
        initialized = true;
    }
    
    Rotor(std::string _my_str, int _curr_rotation, Rotor& _next_rotor, Rotor& _prev_rotor) : my_str(_my_str), curr_rotation(_curr_rotation), next_rotor(&_next_rotor), prev_rotor(&_prev_rotor) {
        rotate(curr_rotation);

        initialized = true;
    }
    
    /*
    void rotate simulates the rotation of a rotor; the encoding string (my_str) is shifted to the right by int offset turns.
     rotate "abcdef" by offset = 3 results in "defabc".
     modulus offset and rotation to simulate rotation.
     */
    void rotate (int offset) {
        int full_spins = 0;
        curr_rotation += offset;
        while (curr_rotation >= my_str.size()) {
            full_spins++;
            curr_rotation -= my_str.size();
        }
        offset %= my_str.size();
        
        const int OFFSET_FACTOR = 17; // 17 in summers
        if (full_spins > 0 && next_rotor->initialized) {
            next_rotor->rotate(full_spins * OFFSET_FACTOR);
        }
        
        my_str = my_str.substr(offset, my_str.size()) + my_str.substr(0, offset);
        
        make_switch_str();
        
        // for debugging
        if (initialized) {
            std::cout << my_str << std::endl;
            std::cout << switch_str << std::endl << std::endl;
        }
    }
    
    void make_switch_str () {
        for (size_t i = 0; i < my_str.size(); i++) {
            switch_str[my_cast(my_str[i])] = static_cast<char>(i + 97);
        }
    }
    
    /*
     return_encoded_index will return the index of the encoded char in switch_str OR my_str
     */
    size_t return_encoded_index (char c) {
        return my_cast(c);
    }
    
    /*
     return_ss_encoded_char will return the singly encoded char in switch_str
     */
    char return_ss_encoded_char (char c) {
        return switch_str[return_encoded_index(c)];
    }
    
    /*
     return_ms_encoded_char will return the singly encoded char in my_str
     */
    char return_ms_encoded_char (char c) {
        return my_str[return_encoded_index(c)];
    }
    
};

/*
Class Reflector publicly inherits Rotor.
Class Reflector takes 3 arguments: a string of length 26 (ordering of encoding key), an int (initial offset), and 1 pointer to a Rotor ("prev_ptr" == "next_rotor").
 */
class Reflector : public Rotor {
public:
    Reflector(){
    }
    Reflector (std::string _my_str, int _curr_rotation, Rotor& _adjacent_rotor) : Rotor(_my_str, _curr_rotation, _adjacent_rotor, _adjacent_rotor) {
    }
};


/*
 global my_cast casts a char into an int, then shifts by lowercase a
 returns 0 for 'a', 1 for 'b', . . . , 25 for 'z'
 NOT compatible with uppercase letters
 */
int my_cast(char c) {
    return static_cast<int>(c) - 97;
}

/*
 global encode_decode uses the enigma algorithm to encode or decode a string. It works bidirectionally.
 encode_decode takes a string to encode/decode, 3 rotors (passed by reference), and a reflector (passed by ref).
 Returns an encoded/decoded string.
 */
std::string encode_decode (const std::string& str, Rotor& rotor1, Rotor& rotor2, Rotor& rotor3, Reflector& reflector) {
    std::string ans;
    for (size_t i = 0; i < str.size(); i++) {
        if (isdigit(str[i])) { // Numbers:
            ans += str[i];
        } else if (str[i] == ' ') { // For any spaces:
            ans += " ";
        } else {
            if (isupper(str[i])) { // Uppercase letters:
                char encoded = encode_decode_char (tolower(str[i]), rotor1, rotor2, rotor3, reflector);
                ans += toupper(encoded);
            } else if (islower(str[i])) { // Lowercase letters:
                char encoded = encode_decode_char (str[i], rotor1, rotor2, rotor3, reflector);
                ans += encoded;
            } else { // Special characters or anything else:
                ans += str[i];
            }
        }
        
    }
    
    return ans;
}

/*
 encode_decode_char encodes or decodes a single char. Returns a char.
 */
char encode_decode_char (char c, Rotor& rotor1, Rotor& rotor2, Rotor& rotor3, Reflector& reflector) {
    char ch = c;
    size_t i;

    // BEWARE SPAGHETTI CODE:
    
    ch = rotor1.my_str[my_cast(ch)];
    
    i = rotor1.return_encoded_index(ch);
    
    ch = rotor2.my_str[i];
    i = rotor2.return_encoded_index(ch);
    
    ch = rotor3.my_str[i];
    i = rotor3.return_encoded_index(ch);

    ch = reflector.my_str[i];
    i = reflector.return_encoded_index(ch);
    
    /*
     The following line reflects the 'signal' in a Gauss-summation-like manner.
     That is, the first and last chars are paired, the second and second-to-last are paired, etc.
     This does not not affect the efficacy of the encryption, simply my sanity.
     */
    i = reflector.my_str.size() - i - 1;
    ch = reflector.switch_str[i];
    
    i = reflector.return_encoded_index(ch);
    ch = rotor3.switch_str[i];
    
    i = rotor3.return_encoded_index(ch);
    ch = rotor2.switch_str[i];
    
    i = rotor2.return_encoded_index(ch);
    ch = rotor1.switch_str[i];
    
    i = rotor1.return_encoded_index(ch);
    ch = rotor1.my_str[i];
    
    ch = static_cast<char>(i+97);

    // END SPAGHETTI CODE.
    
    /*
     Rotate the first rotor by ROTATE_FACTOR offset after each char. Chose 7 because it is a prime number. Should make it harder to crack.
     */
    const int ROTATE_FACTOR = 7; //7 in summers
    rotor1.rotate(ROTATE_FACTOR);
    
    return ch;
}

int main() {
    /*
     Default offset is 0 0 0 0
     */
    int offset1 = 0, offset2 = 0, offset3 = 0, offset4 = 0;
    std::string message;
    
    std::cout << "You have booted up the superior Enigma machine.\n\n";
    std::cout << "Enter your 4 desired offsets separated by spaces.\n";
    
    /*
     Offsets support any 4 numbers or any four strings (because the strings will get casted to ints giving their memory length in bytes).
     */
    std::cin >> offset1 >> offset2 >> offset3 >> offset4;
    
    std::cout << "Enter your message to encode or decode.\n";
    
    // Flush the buffer before getline()
    std::cin.clear();
    fflush(stdin);
    getline(std::cin, message);

    
    Rotor rotor1;
    Rotor rotor2;
    Rotor rotor3;
    Reflector reflector;
    
    /*
     Rotors are pre-set with randomized alphabet keys to simulate Enigma hard-wiring.
     Note they are initially instantiated with 0 offset. This is because I was stupid with my construction of my Rotors. (Instatiating rotor1 with offset >=26 WOULD rotate rotor2, but then rotor2 is instantiated with a new offset and the old offset is lost.)
     */
    rotor1 = Rotor("mhnlxqfskavyijwdepgbrotcuz", 0, rotor2);
    rotor2 = Rotor("bzrcjlpmxinhayvqegwskfutdo", 0, rotor3, rotor1);
    rotor3 = Rotor("xjnhdpyflqirvswmgazkotcube", 0, reflector, rotor2);
    reflector = Reflector("zlbxgokayefidjnuvcqwhtrpms", 0, rotor3);
    
    std::cout << ". . . . . . . . Rotors are spinning . . . . . . . . .\n\n";

    rotor1.rotate(offset1);
    rotor2.rotate(offset2);
    rotor3.rotate(offset3);
    reflector.rotate(offset4);
    
    std::cout << ". . . . . Message is being encoded/decoded . . . . .\n\n";
    
    std::string encoded_decoded = encode_decode(message, rotor1, rotor2, rotor3, reflector);
    
    std::cout << "Message has been encoded/decoded!\n\n";
    
    std::cout << "Your encoded/decoded message is:\n-------------------------------------------------------\n\n" << encoded_decoded << "\n\n-------------------------------------------------------\n";
    
    return 0;
}
