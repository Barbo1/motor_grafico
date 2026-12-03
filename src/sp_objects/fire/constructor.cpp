#include "../../../headers/sp_objects/fire.hpp"
#include "../../../headers/primitives/math.hpp"

FireFigure::FireFigure (
  float q, 
  MemDir2 pos, 
  MemDir2 dims, 
  MemDir2 screen2, 
  MemDir4 outer_color, 
  MemDir4 inner_color
) {

  this->outer_color = outer_color;
  this->inner_color = inner_color;
  this->pos = pos;
  this->dims = dims;

  // information to scalate and locate points in the screen.
  Dir2 cos_sin_q_1 = cos_sin_c(q).turn(); 
  Dir2 cos_sin_q_2 = cos_sin_c(1.57079f - q).turn();

  __m128 AB4 = _mm_fmadd_ps(
    cos_sin_q_1.v, 
    _mm_set_ps(-0.015625f, -0.0625, 0.03906f, -0.03906f), 
    _mm_set_ps(0.45f, -0.18f, 0.45f, 0.16f)
  ); 
  __m128 AB3 = _mm_fmadd_ps(
    cos_sin_q_1.v, 
    _mm_set_ps(0.03125, -0.03125, 0.03125, 0.015625f), 
    _mm_set_ps(0.2f, -0.3, 0.2f, 0.3f)
  );
  __m128 AB2 = _mm_set_ps(-0.033375f, -0.419791f, -0.023383f, 0.422917f);
  __m128 AB1 = _mm_set_ps(-0.15, -0.3, -0.15, 0.3);
  __m128 AB0 = _mm_set_ps(-0.248966f, -0.200741f, -0.248966f, 0.2);
  __m128 C0 = _mm_set_ps(-0.248966f, -0.013800f, -0.248966f, -0.013800f);

  // middle point between 3 and 4.
  __m128 v32 = _mm_sub_ps(AB3, AB2);
  __m128 aux = _mm_mul_ps(v32, v32);
  v32 = _mm_mul_ps(
    v32, 
    _mm_rsqrt_ps(_mm_permute_ps(_mm_hadd_ps(aux, _mm_undefined_ps()), 0b01010000))
  );
  __m128 b32 = _mm_fmsub_ps(_mm_add_ps(AB4, AB3), _mm_set1_ps(0.5f), AB2);

  __m128 AB43 = _mm_fmadd_ps(
    _mm_permute_ps(_mm_hadd_ps(_mm_mul_ps(v32, b32), _mm_undefined_ps()), 0b01010000),
    v32, 
    AB2
  );

  __m128 P = _mm_fmadd_ps(
    _mm_blend_ps(cos_sin_q_2.v, cos_sin_q_1.v, 0b1010), 
    _mm_set_ps(0.015625f, 0.2f, 0.015625f, 0.2f), 
    _mm_set_ps(0.75f, 0.f, 0.75f, 0.f)
  );
  
  this->dims_min = MemDir2 (
    -0.4f * dims.x + pos.x, 
    -std::bit_cast<float>(_mm_extract_ps(P, 1)) * dims.y + pos.y
  );
  this->dims_max = MemDir2 (
    0.4f * dims.x + pos.x, 
    0.24896f * dims.y + pos.y
  );

  this->dims_min = {
    (this->dims_min.x - screen2.x) / screen2.x,
    (this->dims_min.y - screen2.y) / screen2.y
  };

  this->dims_max = {
    (this->dims_max.x - screen2.x) / screen2.x,
    (this->dims_max.y - screen2.y) / screen2.y
  };

  // middle point between 4 and P.
  __m128 uP4 = _mm_sub_ps(P, AB4);
  __m128 vP4 = _mm_sub_ps(AB4, AB43);
  __m128 aux1 = _mm_mul_ps(vP4, uP4);
  __m128 aux2 = _mm_mul_ps(_mm_fmsub_ps(_mm_add_ps(P, AB4), _mm_set1_ps(0.5f), AB43), uP4);
  __m128 ABP4 = _mm_fmadd_ps(_mm_div_ps(
    _mm_permute_ps(_mm_hadd_ps(aux2, _mm_undefined_ps()), 0b01010000),
    _mm_permute_ps(_mm_hadd_ps(aux1, _mm_undefined_ps()), 0b01010000)
  ), vP4, AB43);

  // reescalate and reposition points.
  __m128 scale = _mm_set_ps(-dims.y, dims.x, -dims.y, dims.x);
  __m128 dev = _mm_set_ps(pos.y, pos.x, pos.y, pos.x);
  C0 = _mm_fmadd_ps(C0, scale, dev);
  AB0 = _mm_fmadd_ps(AB0, scale, dev);
  AB1 = _mm_fmadd_ps(AB1, scale, dev);
  AB2 = _mm_fmadd_ps(AB2, scale, dev);
  AB3 = _mm_fmadd_ps(AB3, scale, dev);
  AB4 = _mm_fmadd_ps(AB4, scale, dev);
  AB43 = _mm_fmadd_ps(AB43, scale, dev);
  ABP4 = _mm_fmadd_ps(ABP4, scale, dev);
  P = _mm_fmadd_ps(P, scale, dev);

  __m128 twos = _mm_set1_ps(-2.f);

  // P -> ABP4 -> AB4
  {
    __m128 As_1 = _mm_fmadd_ps(ABP4, twos, _mm_add_ps(P, AB4));
    __m128 Bs_1 = _mm_sub_ps(AB4, ABP4);
    __m128 Cs_1 = AB4;
    __m128 Ds_1 = _mm_fmsub_ps(ABP4, ABP4, _mm_mul_ps(P, AB4));

    _mm_storel_pi((__m64*)&this->fire_data[0][0], As_1);
    _mm_storel_pi((__m64*)&this->fire_data[0][1], Bs_1);
    _mm_storel_pi((__m64*)&this->fire_data[0][2], Cs_1);
    _mm_storel_pi((__m64*)&this->fire_data[0][3], Ds_1);

    _mm_storeh_pi((__m64*)&this->fire_data[4][0], As_1);
    _mm_storeh_pi((__m64*)&this->fire_data[4][1], Bs_1);
    _mm_storeh_pi((__m64*)&this->fire_data[4][2], Cs_1);
    _mm_storeh_pi((__m64*)&this->fire_data[4][3], Ds_1);
  }

  // AB4 -> AB43 -> AB3
  {
    __m128 As_1 = _mm_fmadd_ps(AB43, twos, _mm_add_ps(AB3, AB4));
    __m128 Bs_1 = _mm_sub_ps(AB3, AB43);
    __m128 Cs_1 = AB3;
    __m128 Ds_1 = _mm_fmsub_ps(AB43, AB43, _mm_mul_ps(AB3, AB4));

    _mm_storel_pi((__m64*)&this->fire_data[1][0], As_1);
    _mm_storel_pi((__m64*)&this->fire_data[1][1], Bs_1);
    _mm_storel_pi((__m64*)&this->fire_data[1][2], Cs_1);
    _mm_storel_pi((__m64*)&this->fire_data[1][3], Ds_1);

    _mm_storeh_pi((__m64*)&this->fire_data[5][0], As_1);
    _mm_storeh_pi((__m64*)&this->fire_data[5][1], Bs_1);
    _mm_storeh_pi((__m64*)&this->fire_data[5][2], Cs_1);
    _mm_storeh_pi((__m64*)&this->fire_data[5][3], Ds_1);
  }

  // AB3 -> AB2 -> AB1
  {
    __m128 As_1 = _mm_fmadd_ps(AB2, twos, _mm_add_ps(AB3, AB1));
    __m128 Bs_1 = _mm_sub_ps(AB1, AB2);
    __m128 Cs_1 = AB1;
    __m128 Ds_1 = _mm_fmsub_ps(AB2, AB2, _mm_mul_ps(AB3, AB1));

    _mm_storel_pi((__m64*)&this->fire_data[2][0], As_1);
    _mm_storel_pi((__m64*)&this->fire_data[2][1], Bs_1);
    _mm_storel_pi((__m64*)&this->fire_data[2][2], Cs_1);
    _mm_storel_pi((__m64*)&this->fire_data[2][3], Ds_1);

    _mm_storeh_pi((__m64*)&this->fire_data[6][0], As_1);
    _mm_storeh_pi((__m64*)&this->fire_data[6][1], Bs_1);
    _mm_storeh_pi((__m64*)&this->fire_data[6][2], Cs_1);
    _mm_storeh_pi((__m64*)&this->fire_data[6][3], Ds_1);
  }

  // AB1 -> AB0 -> C0
  {
    __m128 As_1 = _mm_fmadd_ps(AB0, twos, _mm_add_ps(AB1, C0));
    __m128 Bs_1 = _mm_sub_ps(C0, AB0);
    __m128 Cs_1 = C0;
    __m128 Ds_1 = _mm_fmsub_ps(AB0, AB0, _mm_mul_ps(AB1, C0));

    _mm_storel_pi((__m64*)&this->fire_data[3][0], As_1);
    _mm_storel_pi((__m64*)&this->fire_data[3][1], Bs_1);
    _mm_storel_pi((__m64*)&this->fire_data[3][2], Cs_1);
    _mm_storel_pi((__m64*)&this->fire_data[3][3], Ds_1);

    _mm_storeh_pi((__m64*)&this->fire_data[7][0], As_1);
    _mm_storeh_pi((__m64*)&this->fire_data[7][1], Bs_1);
    _mm_storeh_pi((__m64*)&this->fire_data[7][2], Cs_1);
    _mm_storeh_pi((__m64*)&this->fire_data[7][3], Ds_1);
  }
}
