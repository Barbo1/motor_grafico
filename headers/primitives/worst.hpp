/* 
 * This module was made to store data in a tree. It defines the wordSet class that can store words
 * in a tree that represents a set. The wordSets don't work for words larger than MAX_LEN_WORD, 
 * and the amount of letters allowed are LETTER_QUAN. Methods:
 *  -> that can change the set: 
 *      - aggregate_word, delete_word.
 *  -> that doesn't alloc new memory: 
 *      - is_word, get_words_number, get_words_l, get_words_r.
 *  -> that create an enterely new set:
 *      - +, -, *, n_defined, find_subword
 * */

#pragma once

#include "./arena.hpp"
#include "./types_definition.hpp"

#include <cstdint>
#include <vector>
#include <string>

using nodeWS = WordSetNode *;
class WordSet {
  private:
    uint64_t max_word_len;
    uint64_t global_index;
    DynamicalArena* darena;

    /* Create a new node using the DynamicalArena asociated with the object. The parameter
     * global_index is used to calculate the index of the new word in case such word finishes
     * there.
     * */
    nodeWS create_node (
      char letter, 
      uint64_t curr_index,
      uint64_t* global_index, 
      nodeWS son = nullptr, 
      nodeWS sibling = nullptr
    );

    /* Make a copy of the intern structure below a node of the WordSet and return it. If the 
     * parameter first == false, the procedure also will copy the structure along.
     * */
    nodeWS copy_nodes (
      nodeWS node, 
      uint64_t* global_index, 
      bool first = true
    ); 

    /* Delete a node, and the nodes below and along it. */
    void delete_nodes (
      nodeWS node
    );

    /* Returns the quantity of nodes below this one + 1. */
    unsigned many_nodes (nodeWS node);
    
    /* Return a node that contain the words below either ws_1 or ws_2. 
     * preconditions: ws_1, ws_2 != nullptr.
     * */
    nodeWS aux_sum (
      nodeWS ws_1, 
      nodeWS ws_2, 
      uint64_t* global_index
    );

    /* Return a node that contain the words below both ws_1 and ws_2.
     * preconditions: ws_1, ws_2 != nullptr.
     * */
    nodeWS aux_int (
      nodeWS ws_1, 
      nodeWS ws_2, 
      uint64_t* global_index
    );

    /* Return a node that contains the words below ws_1 with height less than top.
     * preconditions: node != nullptr.
     * */
    nodeWS aux_less (
      nodeWS node, 
      unsigned n, 
      unsigned & top, 
      uint64_t* global_index
    );

    /* Return a node that contain the words below ws_1 with the words with length greater than top.
     * preconditions: node != nullptr.
     * */
    nodeWS aux_great (
      nodeWS node, 
      unsigned n, 
      unsigned & top, 
      uint64_t* global_index
    );

    /* Return a node that contain the words below ws_1 but no ws_2.
     * preconditions: ws_1, ws_2 != nullptr.
     * */
    nodeWS aux_sub (
      nodeWS ws_1, 
      nodeWS ws_2, 
      uint64_t* global_index
    );

    /* Put the words that start in tr in the std::vector vt by increase-lenght order. */
    void aux_ordered_by_length (
      nodeWS node, 
      std::string str, 
      unsigned char m, 
      std::vector<std::string> * vt
    );

    /* Return the lenght of the most large word counting below the node. */
    unsigned char aux_get_largest (
      nodeWS node, 
      unsigned char m
    );

    /* Return a copy of the nodes that leads to, or follow, a node in the n-height that have a
     * 'letter' character, counting n below the node passed by parameter.
     * */
    // +, -, *, !, n_defined, find_subword
    nodeWS aux_n_defined (
      nodeWS node, 
      unsigned len, 
      char & letter, 
      unsigned char & n, 
      uint64_t* global_index
    );

    /* Calculate the quantity of the words below the node. */
    unsigned aux_many_word (nodeWS node);

    /* Return a copy of the nodes that leads to, or follow, a node that have a secuences of nodes
     * with the subword in str.
     * */
    nodeWS aux_find_subword (
      nodeWS node, 
      unsigned pos, 
      const char * str, 
      const unsigned & n,
      uint64_t* global_index
    ); 

    nodeWS root;
  public:
    WordSet (DynamicalArena* darena);
    WordSet (const WordSet &);
    WordSet (WordSet &&) noexcept;
    WordSet & operator= (const WordSet &);
    WordSet & operator= (WordSet &&) noexcept;
    ~WordSet ();

    /* Put the word in the WordSet. Return 0 if all was ok, return 1 if there were a problem and
     * the word will not be aggregated. Theoretically, is posible to aggregate an word while having
     * an iterator to another word in any case.
     * */
    int aggregate_word (std::string_view word);

    /* Quit the word of the WordSet. Return 0 if all was ok, return 1 if there were a problem and
     * the word will not be deleted.
     * */
    int delete_word (const std::string & word);

    /* Return n > 0 if the parameter is in the WordSet, return n == 0 otherwise. */
    uint64_t is_word (const std::string & word);

    /* Return the size. */
    unsigned size ();

    /* Return the current value of the global index. */
    uint64_t current_global ();

    /* Return the number of the words in the WordSet. */
    unsigned many_word ();

    /* Return a vector with the words in the utter set, in increase-lenght order. */
    std::vector<std::string> ordered_by_length (); 

    /* Make a WordSet with the words of both operands. */
    WordSet operator+ (const WordSet &);

    /* Make a WordSet with the elements in ws1 who are not in ws2. */
    WordSet operator- (const WordSet &);

    /* Make a WordSet with the words that are in both operands. */
    WordSet operator* (const WordSet &);

    /* Make a WordSet with the words that have a length shorter than the parameter. */
    WordSet operator< (unsigned top_length);

    /* Make a WordSet with the words that have a length larger than the parameter. */
    WordSet operator> (unsigned base_length);

    /* Make a WordSet with the words who's (unsigned parameter)-th letter is the defined by (char
     * paramenter).
     * Precondition: unsigned char parameter > 0
     * */
    WordSet n_defined (unsigned char position, char letter);

    /* Make a WordSet with the words that contain the parameter.
     * ie.: parameter = "in" ->
     *      ...the WordSet could contain: "in", "inside", "minus", "principle", ...
     *      ...and couldn't contain: "hello", "cry", "breath", "notion", ...
     * Precodition: s != "";
     * */
    WordSet find_subword (const std::string & subword);

    /* The iterators are arrays of nodeWS of length MAX_LEN_WORD in where are stored the exact path
     * to reach a word. It is useless after draw on the final word. If a iterator is used after the
     * pointed word is deleted, the program will fail. The trick is to not have an iterator while
     * deleting a word randomly from the set, but is posible delete if the iterator is pointing
     * another one.
     * */
    class iterator {
      private:
        nodeWS* _nodes_;
        signed char _large_ = 0;
        signed char _max_word_len_ = 0;

      public:
        iterator ();
        iterator (const WordSet &);
        iterator (const iterator &);
        iterator (iterator &&);
        iterator operator= (const iterator &);
        iterator operator= (iterator &&);
        ~iterator ();

        /* Return the pointed word by this iterator. */
        std::string operator* ();

        /* Return true if both iterators points at the same word, in the same set. */
        bool operator== (const iterator&);

        /* Return true if this iterator is pointing "after" the last word
         * in the set, false otherwise.
         * */
        bool is_finished ();

        /* Move forward this iterator to the next word. If the operation is used when is_finished()
         * return true, an error will ocurre.
         * */
        iterator& operator++ ();

        friend class WordSet;
    };

    /* Return an iterator that points at the word passed by parameter. If the word isn't in the set,
     * an finished iterator will be returned.
     * */
    iterator find_word (const std::string & word);

    /* Quit the word of the WordSet. The iterator passed by parameter will last finished.
     * */
    void delete_word (iterator & it);
};
