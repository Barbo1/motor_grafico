#include "../../../../../headers/concepts/visualizer.hpp"
#include "../../../../../headers/primitives/file_processing.hpp"
#include <cstdint>
#include <ranges>
#include <vector>

/* Constructs a 3D figure due the information given a .obj file referenced by the 
 * variable path. If it will be assosiated with an image, it is referenced by the 
 * varialbe img. Both are paths to the corresponding files. The uv_hiding variable 
 * tells the implementation to not read the uv mapping vectors, so that a plain 
 * object could be defined.
 *
 * types of correct cases:
 *  0 -> object created with an image,
 *  1 -> object created without an image(cannot be printed).
 *
 * types of errors:
 *  -1 -> cannot import 3D figure in the path,
 *  -2 -> Error in position vector while reading : float number malformed(1),
 *  -3 -> Error in position vector while reading : float number malformed(2),
 *  -4 -> Error in position vector while reading : float number malformed(3),
 *  -5 -> Error in normal vector while reading : float number malformed(1),
 *  -6 -> Error in normal vector while reading : float number malformed(2),
 *  -7 -> Error in normal vector while reading : float number malformed(3),
 *  -8 -> Error in texture vector while reading : float number malformed(1),
 *  -9 -> Error in texture vector while reading : float number malformed(2),
 *  -10 -> Error in face while reading : structure different from n/m/p for faces were found,
 *  -11 -> Error in face while reading : integer number malformed,
 *  -12 -> Error in face while reading : integer number represents incorrect position(v),
 *  -13 -> Error in face while reading : integer number represents incorrect position(vt),
 *  -14 -> Error in face while reading : integer number represents incorrect position(vn),
 *  -15 -> Error in face while reading : found two different normals for the same face(vn),
 *  -16 -> Error in obj while reading : There were found more than one object in the file, finishing reading,
 *  -17 -> Error in image charging: the image cannot be created,
 *  -18 -> Error in image charging: the image cannot be charged.
 * */

Visualizer<D3FIG>::Visualizer (Global* glb, std::string path, int* error, std::string img, bool uv_hiding) noexcept {
  this->info = std::make_shared<Info> ();

  SequentialFileReader file = SequentialFileReader(path, error);
  if (*error != 0) {
    *error = -1;
    return;
  }

  auto erase_all_info = [&] () {
    this->info->vectors.clear();
    this->info->normals.clear();
    this->info->mapping.clear();
    this->info->indeces.clear();
  };
        
  if (uv_hiding) {
    this->info->mapping.push_back(Dir2(0,0));
  }

  float elem1, elem2, elem3;
  int obj_count = 0;
  std::string str;
  while (!file.finished()) {
    str = file.read_word();

    /* the current line of the file corresponds to... */
    /* ... a positon vector(three dimentions). */
    if (str == "v") {
      elem1 = file.read_float(error);
      if (*error != 0) {
        *error = -2;
        erase_all_info();
        return;
      }

      elem2 = file.read_float(error);
      if (*error != 0) {
        *error = -3;
        erase_all_info();
        return;
      }

      elem3 = file.read_float(error);
      if (*error != 0) {
        *error = -4;
        erase_all_info();
        return;
      }

      this->info->vectors.push_back( Dir3 { elem1, elem2, elem3 } );

    /* ... a normal vector(three dimentions). */
    } else if (str == "vn") {
      elem1 = file.read_float(error);
      if (*error != 0) {
        *error = -5;
        erase_all_info();
        return;
      }

      elem2 = file.read_float(error);
      if (*error != 0) {
        *error = -6;
        erase_all_info();
        return;
      }

      elem3 = file.read_float(error);
      if (*error != 0) {
        *error = -7;
        erase_all_info();
        return;
      }

      this->info->normals.push_back( Dir3 { elem1, elem2, elem3 } );

    /* ... a uv mapping vector(two dimentions). */
    } else if (str == "vt") {
      elem1 = file.read_float(error);
      if (*error != 0) {
        *error = -8;
        erase_all_info();
        return;
      }

      elem2 = file.read_float(error);
      if (*error != 0) {
        *error = -9;
        erase_all_info();
        return;
      }

      if (!uv_hiding)
        this->info->mapping.push_back( Dir2 { elem1, elem2 } );

    /* ... the information of a face. */
    } else if (str == "f") {
      Face ret;
      uint64_t arr[3];

      for (int i = 0; i < 3; i++) {
        str = file.read_word();
        char * last;
        auto parts = std::views::split(str, '/');

        /* Allways n/m/p structure... */
        if (std::ranges::distance(parts) != 3) {
          *error = -10;
          erase_all_info();
          return;
        }
        
        /* read the ints. */
        int many = 0;
        for (const auto str: parts) {
          uint64_t res = strtoull(str.data(), &last, 0);

          if (res == 0) {
            *error = -11;
            erase_all_info();
            return;
          }

          arr[many++] = res - 1;
        }

        /* evaluating if represents correct positions. */

        if (this->info->vectors.size() <= arr[0]) {
          *error = -12;
          erase_all_info();
          return;
        } else ret.pos[i] = arr[0];

        if (uv_hiding) ret.map[i] = 0;
        else {
          if (this->info->mapping.size() <= arr[1]) {
            *error = -13;
            erase_all_info();
            return;
          } else ret.map[i] = arr[1];
        }

        if (i == 0) {
          if (this->info->normals.size() <= arr[2]) {
            *error = -14;
            erase_all_info();
            return;
          } else ret.nor = arr[2];
        } else {
          if (ret.nor != arr[2]) {
            *error = -15;
            erase_all_info();
            return;
          }
        }
      }

      this->info->indeces.push_back(ret);

    /* ... a new object(only one object accepted). */
    } else if (str == "o") {
      obj_count++;
      if (obj_count >= 2) {
        *error = -16;
        erase_all_info();
        return;
      }
    }

    /* skipping data until the end of the line. */
    file.skip_until('\n');
  }

  /* Aggregating an image if present. */
  if (img != "") {
    int w, h;
    Uint32* pixels = charging_PNG_to_memory (img, w, h);

    std::size_t size = h * w * sizeof(uint32_t);
    ImageGPU image = vulkan_create_image (
      glb->device, 
      glb->memdev, 
      h, 
      w, 
      size,
      glb->actual_offset,
      error
    );
    if (*error != 0) {
      *error = -17;
      delete [] pixels;
      erase_all_info();
      return;
    }

    vulkan_charge_image(
      glb->device, 
      glb->memdev, 
      image, 
      (void*)pixels, 
      size, 
      error
    );
    if (*error != 0) {
      *error = -18;
      delete [] pixels;
      erase_all_info();
      return;
    }
  
    *error = 0;
    this->texture = image;
  } else {
    *error = 1;
    erase_all_info();
  }
}
