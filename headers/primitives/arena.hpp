#pragma once

#include "./types_definition.hpp"

#include <cstddef>
#include <type_traits>

struct ArenaConstexFlag {
  std::byte* context_current;
  std::size_t context_remaining;
};

class Arena {
  private:
    std::byte* init_ptr;
    std::byte* curr_ptr;
    std::size_t size, remaining;
  public:
    Arena(std::size_t size);
    ~Arena();

    std::byte* allocd(std::size_t size, std::size_t alignment = 1);
    std::byte* allocp(std::size_t size, std::size_t pot = 0);

    template<typename T> T* talloc(std::size_t size) {
      return (T*)(this->allocp(size * sizeof(T)));
    }

    template<typename T> T* atalloc(std::size_t size) {
      return (T*)(this->allocd(size * sizeof(T), alignof(T)));
    }

    ArenaConstexFlag get_context();
    void go_back_context(ArenaConstexFlag);

    void restart();
};

class DynamicalArena {
  private:
    std::byte* curr_ptr;
    std::vector<std::byte*> ptr_blocks;
    std::size_t size, remaining;

    // pointers to free memory.
    MaskObject* freed_mo;
    JsonTreeNode* freed_jtn;
    WordSetNode* freed_wsn;

  public:
    DynamicalArena(std::size_t size);
    ~DynamicalArena();
  
    template<typename T> T* alloc () {

      /* Depending on the type, search the corresponding stack of freed 
       * elements to get one. 
       * */
      if constexpr (std::is_same_v<T, MaskObject>) {
        if (this->freed_mo != nullptr) {
          MaskObject* current = this->freed_mo;
          this->freed_mo = this->freed_mo->next;
          return current;
        }
      } else if constexpr (std::is_same_v<T, JsonTreeNode>) {
        if (this->freed_jtn != nullptr) {
          JsonTreeNode* current = this->freed_jtn;
          this->freed_jtn = this->freed_jtn->next_level;
          return current;
        }
      } else if constexpr (std::is_same_v<T, WordSetNode>) {
        if (this->freed_wsn != nullptr) {
          WordSetNode* current = this->freed_wsn;
          this->freed_wsn = this->freed_wsn->sibling;
          return current;
        }
      } else {
        static_assert(false, "The type passed to DynamicalArena::alloc is not a known type.");
      }

      /* below this executes when there are no already freed elements 
       * for the type. 
       * */
      uintptr_t iptr = reinterpret_cast<uint64_t>(this->curr_ptr);
      uintptr_t align_offset = ~(iptr - 1) & (alignof(T) - 1);
      std::size_t complete_size = sizeof(T) + align_offset;

      if (this->remaining < complete_size) {
        this->remaining = this->size;
        this->curr_ptr = (std::byte*)malloc(this->size);
        this->ptr_blocks.push_back(this->curr_ptr);

        iptr = reinterpret_cast<uint64_t>(this->curr_ptr);
        align_offset = ~(iptr - 1) & (alignof(T) - 1);
        complete_size = sizeof(T) + align_offset;
      }

      this->curr_ptr += complete_size;
      this->remaining -= complete_size;
      return reinterpret_cast<T*>(iptr + align_offset);
    }

    template<typename T> void free (T* obj) {
      if constexpr (std::is_same_v<T, MaskObject>) {
        if (obj != nullptr) {
          obj->next = this->freed_mo;
          this->freed_mo = obj;
        }
      } else if constexpr (std::is_same_v<T, JsonTreeNode>) {
        if (obj != nullptr) {
          obj->next_level = this->freed_jtn;
          this->freed_jtn = obj;
        }
      } else if constexpr (std::is_same_v<T, WordSetNode>) {
        if (obj != nullptr) {
          obj->sibling = this->freed_wsn;
          this->freed_wsn = obj;
        }
      } else {
        static_assert(false, "The type passed to DynamicalArena::free is not a known type.");
      }
    }
    
    void complete_free_mo (MaskObject*);
};

/*
template<typename T>
class ListDA {
  private:
    std::size_t n;
    T* elems;
    DynamicalArena* darena;

  public:
    ListDA(DynamicalArena& arena);
    ListDA(const ListDA&);
    ListDA(ListDA&&);
    ListDA operator=(const ListDA&);
    ListDA operator=(ListDA&&);

    template<T> void push_back(T);
    template<T> T pop_back();
    template<T> T back();
    
    std::size_t size();

    
};
*/
