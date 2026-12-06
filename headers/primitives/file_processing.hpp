#pragma once

#include "./arena.hpp"
#include "./worst.hpp"

#include <fstream>
#include <vector>
#include <cstdint>
#include <cstdint>

/* This object is used to read files securely and effitiently in space. It is meant to read data 
 * by characters and sequentialy. The SQT_BUFF_LIMIT is the length of the internal buffer size 
 * used to store the data readed. The errors returned could be:
 *  ->  0: no error,
 *  -> -1: an EOF error: the folder is setted in finished state,
 *  -> -2: an reading error: inconsistent information between readed and expected.
 * */

const int SQT_BUFF_LIMIT = 4096;

class SequentialFileReader {
  private:
    std::ifstream fil;
    std::string path;
    std::size_t pos, lim, curr_file_pos, lim_file_pos;
    char buffer[SQT_BUFF_LIMIT];
    bool is_lim;

  public:
    SequentialFileReader (std::string path, int * error) noexcept;
    ~SequentialFileReader ();

    std::string get_path ();
    std::size_t get_file_position ();
    void set_file_position (std::size_t n);

    /* Test or set the file in finished mode. */
    bool finished ();
    void finish ();

    /* Discards elements until found the stop character, or n exact positions. */
    void skip (std::size_t n);
    void skip_until (char stop);

    /* read the next char or word of data in the file. */
    char read_char ();
    std::string read_word ();

    /* Read a float or int in the file and return it. This is meant to be used 
     * when the data readed constitutes a word, which is entirely the element.
     * */
    uint64_t read_int (int * error);
    float read_float (int * error);

    /* Read n bytes. For each byte, if it is equal to EOF, returns 0. */
    uint8_t read8 ();
    uint16_t read16 ();
    uint32_t read32 ();
    uint64_t read64 ();

    /* Read bytes to fill the array from position s to position f. */
    void fill_buffer (uint8_t* arr, std::size_t s, std::size_t f);
    std::vector<uint8_t> get_vector (std::size_t f);

    /* Tests if there are at least n spare elements. */
    bool spare(std::size_t n);
};



// --------------------------------------------------------------------
// -------------------------- zlib functions --------------------------
// --------------------------------------------------------------------

/* Function to read the nexts N bits of an array of bits that follows 
 * the RFC-1951 specification. It assumes that N < 16.
 * */
uint64_t access_one_bit (const uint8_t* vec, uint64_t& pos);

/* Function to read the nexts N bits of an array of bits that follows 
 * the RFC-1951 specification. It assumes that N < 16 for LSB = true, 
 * N < 8 for LSB = false.
 * */
template<bool LSB = true>
uint64_t access_bit (const uint8_t* vec, uint64_t& pos, uint16_t N) {
  if constexpr (LSB) {
    uint64_t mod_pos = pos & 7;
    uint64_t arr_pos = pos >> 3;
    pos += N;

    uint64_t ret = vec[arr_pos] | vec[arr_pos + 1] << 8 | vec[arr_pos + 2] << 16;
    return (ret >> mod_pos) & ((1 << N) - 1);
  } else {
    uint64_t arr_pos = pos >> 3;
    uint64_t mod_pos = 23 - (pos & 7);
    uint64_t arr_res = mod_pos - N;
    pos += N;

    uint64_t ret = vec[arr_pos] << 8 | vec[arr_pos + 1];
    ret = (0x0F0F & ret) << 8 | (0xF0F0 & ret);
    ret = (0x33333333 & ret) << 4 | (0xCCCCCCCC & ret);
    ret = (0x55555555 & ret) << 2 | (0xAAAAAAAA & ret);
    uint64_t mask = (1 << mod_pos) - (1 << arr_res);
    return (ret & mask) >> arr_res;
  }
}

/* Huffman trees that follows the RFC-1951 specification. It use statical 
 * ONLY memory. 
 * */
class HuffmanTree {
  private: 
    struct huffnode {
      int64_t elem;
      huffnode* branch[2];
    };

    huffnode* root;

    static const std::size_t BL_SIZE = 300;
    static const std::size_t NEXT_SIZE = 300;
    static std::array<uint64_t, 300> bl_count;
    static std::array<uint64_t, 300> next_code;

    void delete_nodes (huffnode* node);
  
  public:
    HuffmanTree (const std::array<uint8_t, 317>& lenghts, uint32_t size, bool* error);
    ~HuffmanTree ();

    class iterator {
      private:
        uint8_t height;
        uint64_t bits;
        std::array<huffnode*, 64> pointed;
        huffnode* root;

      public:
        iterator (const HuffmanTree& tree);
        bool advance (bool bit);
        void go_back ();
        bool finished ();
        uint8_t hieght();

        uint64_t operator* ();
        uint16_t operator& ();
    };
};

/* Inflate algorithm for zlib descompresion, which follows the RFC-1951 
 * specification. 
 * */
bool inflate (const std::vector<uint8_t>& datastream, std::vector<uint8_t>& output);



// --------------------------------------------------------------------
// -------------------------- png functions ---------------------------
// --------------------------------------------------------------------

/* Function to read the nexts N bits, used in the PNG algorithm.
 * It assumes that N < 16.
 * */
uint64_t access_bit_png (const uint8_t* vec, uint64_t& pos, uint64_t N);

/* Given a path to an image of type png, it return an array with the 
 * pixels of the image and the dimentions in the variables passed.
 * */
uint32_t* charging_PNG_to_memory (const std::string& path, int & width, int & height);



// ---------------------------------------------------------------------
// -------------------------- json functions ---------------------------
// ---------------------------------------------------------------------

class JSONParser {
  private:
    JsonTreeNode* root;
    std::vector<JsonTreeNode*> current_position;
    std::vector<JsonTreeNode*> stack_positions;
    WordSet methods;
    DynamicalArena* darena;

  public:
    JSONParser (std::string path, DynamicalArena* darena, int* error);
    ~JSONParser ();

    void begin_reading ();

    void push_current ();
    void pop_top ();

    void access_method (std::string method_name);
    void access_array (uint64_t index);
    
    uint8_t get_type ();
    bool get_bool ();
    double get_number ();
    std::u16string_view get_string ();
};
