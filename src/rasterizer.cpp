#include "rasterizer.h"

using namespace std;

namespace CGL {

  RasterizerImp::RasterizerImp(PixelSampleMethod psm, LevelSampleMethod lsm,
    size_t width, size_t height,
    unsigned int sample_rate) {
    this->psm = psm;
    this->lsm = lsm;
    this->width = width;
    this->height = height;
    this->sample_rate = sample_rate;

    sample_buffer.resize(width * height * sample_rate, Color::White); 
  }

  // Used by rasterize_point and rasterize_line
  void RasterizerImp::fill_pixel(size_t x, size_t y, Color c) {
    // TODO: Task 2: You might need to this function to fix points and lines (such as the black rectangle border in test4.svg)
    // NOTE: You are not required to implement proper supersampling for points and lines
    // It is sufficient to use the same color for all supersamples of a pixel for points and lines (not triangles)
    size_t samples_per_pixel = sample_rate;
    size_t base_idx = (y * width + x) * samples_per_pixel;
    for (size_t i = 0; i < samples_per_pixel; ++i) {
        sample_buffer[base_idx + i] = c;
    }
  }

  // Rasterize a point: simple example to help you start familiarizing
  // yourself with the starter code.
  //
  void RasterizerImp::rasterize_point(float x, float y, Color color) {
    // fill in the nearest pixel
    int sx = (int)floor(x);
    int sy = (int)floor(y);

    // check bounds
    if (sx < 0 || sx >= width) return;
    if (sy < 0 || sy >= height) return;

    fill_pixel(sx, sy, color);
    return;
  }

  // Rasterize a line.
  void RasterizerImp::rasterize_line(float x0, float y0,
    float x1, float y1,
    Color color) {
    if (x0 > x1) {
      swap(x0, x1); swap(y0, y1);
    }

    float pt[] = { x0,y0 };
    float m = (y1 - y0) / (x1 - x0);
    float dpt[] = { 1,m };
    int steep = abs(m) > 1;
    if (steep) {
      dpt[0] = x1 == x0 ? 0 : 1 / abs(m);
      dpt[1] = x1 == x0 ? (y1 - y0) / abs(y1 - y0) : m / abs(m);
    }

    while (floor(pt[0]) <= floor(x1) && abs(pt[1] - y0) <= abs(y1 - y0)) {
      rasterize_point(pt[0], pt[1], color);
      pt[0] += dpt[0]; pt[1] += dpt[1];
    }
  }

  // Rasterize a triangle.
  void RasterizerImp::rasterize_triangle(
    float x0, float y0,
    float x1, float y1,
    float x2, float y2,
    Color color) {
    // // TODO: Task 1: Implement basic triangle rasterization here, no supersampling

    // calculate bounding box
    int minX = floor(min(x0, min(x1, x2)));
    int maxX = ceil (max(x0, max(x1, x2)));
    int minY = floor(min(y0, min(y1, y2)));
    int maxY = ceil (max(y0, max(y1, y2)));

    int ss = (int)std::sqrt(sample_rate);
    float inv_ss = 1.0f / ss;

    // iterate over pixels

    // // iterate over an array
    // for (int y = minY; y <= maxY; y++) {
    //     for (int x = minX; x <= maxX; x++) {
    //         // sample point
    //         float px = x + 0.5f;
    //         float py = y + 0.5f;
    //         // edge function
    //         float e0 = (px - x0)*(y1 - y0) - (py - y0)*(x1 - x0);
    //         float e1 = (px - x1)*(y2 - y1) - (py - y1)*(x2 - x1);
    //         float e2 = (px - x2)*(y0 - y2) - (py - y2)*(x0 - x2);
    //         // whether the point are in the triangle
    //         if ((e0 >= 0 && e1 >= 0 && e2 >= 0) ||
    //             (e0 <= 0 && e1 <= 0 && e2 <= 0)) {
    //             fill_pixel(x, y, color);
    //         }
    //     }
    // }
    // TODO: Task 2: Update to implement super-sampled rasterization
  
    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            // prevent it 
            if (x < 0 || x >= (int)width || y < 0 || y >= (int)height)
            continue;
            // iterate the child-point
            for (int i = 0; i < ss; ++i) {
                for (int j = 0; j < ss; ++j) {
                    // 采样点在像素内的偏移
                    float px = x + (i + 0.5f) * inv_ss;
                    float py = y + (j + 0.5f) * inv_ss;

                    // edge function
                    float e0 = (px - x0)*(y1 - y0) - (py - y0)*(x1 - x0);
                    float e1 = (px - x1)*(y2 - y1) - (py - y1)*(x2 - x1);
                    float e2 = (px - x2)*(y0 - y2) - (py - y2)*(x0 - x2);

                    // whether the point are in the triangle
                    if ((e0 >= 0 && e1 >= 0 && e2 >= 0) ||
                        (e0 <= 0 && e1 <= 0 && e2 <= 0)) {

                        // calculate index in sample buffer
                        size_t sample_index =
                            (y * width + x) * sample_rate + i * ss + j;

                        sample_buffer[sample_index] = color;
                    }
                }
            }
        }
      }
  }

  // TODO: Task 4: Rasterize the triangle, calculating barycentric coordinates and using them to interpolate vertex colors across the triangle
  // Hint: You can reuse code from rasterize_triangle
void RasterizerImp::rasterize_interpolated_color_triangle(
    float x0, float y0, Color c0,
    float x1, float y1, Color c1,
    float x2, float y2, Color c2)
{
    // calculate bounding bo）
    int minX = floor(min(x0, min(x1, x2)));
    int maxX = ceil (max(x0, max(x1, x2)));
    int minY = floor(min(y0, min(y1, y2)));
    int maxY = ceil (max(y0, max(y1, y2)));

    // edge function
    minX = max(minX, 0);
    maxX = min(maxX, (int)width - 1);
    minY = max(minY, 0);
    maxY = min(maxY, (int)height - 1);

    // supersampling（和 rasterize_triangle 一样）
    int ss = (int)std::sqrt(sample_rate);
    float inv_ss = 1.0f / ss;

    float area = (x1 - x0)*(y2 - y0) - (x2 - x0)*(y1 - y0);
    if (area == 0) return; 

    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            for (int i = 0; i < ss; ++i) {
                for (int j = 0; j < ss; ++j) {

                    float px = x + (i + 0.5f) * inv_ss;
                    float py = y + (j + 0.5f) * inv_ss;

                    float alpha = ((x1 - px)*(y2 - py) - (x2 - px)*(y1 - py)) / area;
                    float beta  = ((x2 - px)*(y0 - py) - (x0 - px)*(y2 - py)) / area;
                    float gamma = 1 - alpha - beta;

                    // whether it is in the triangle 
                    if (alpha >= 0 && beta >= 0 && gamma >= 0) {

                        Color color = alpha * c0 + beta * c1 + gamma * c2;

                        // 写入 sample buffer
                        size_t sample_index = (y * width + x) * sample_rate + i * ss + j;
                        sample_buffer[sample_index] = color;
                    }
                }
            }
        }
    }
}

  void RasterizerImp::rasterize_textured_triangle(
    float x0, float y0, float u0, float v0,
    float x1, float y1, float u1, float v1,
    float x2, float y2, float u2, float v2,
    Texture& tex)
  {
    // TODO: Task 5: Fill in the SampleParams struct and pass it to the tex.sample function.

    // TODO: Task 6: Set the correct barycentric differentials in the SampleParams struct.
    // Hint: You can reuse code from rasterize_triangle/rasterize_interpolated_color_triangle
    int minX = floor(min(x0, min(x1, x2)));
    int maxX = ceil (max(x0, max(x1, x2)));
    int minY = floor(min(y0, min(y1, y2)));
    int maxY = ceil (max(y0, max(y1, y2)));

    int ss = (int)sqrt(sample_rate);
    float inv_ss = 1.0f / ss;
    float area = (x1 - x0)*(y2 - y0) - (x2 - x0)*(y1 - y0);

    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            for (int i = 0; i < ss; ++i) {
                for (int j = 0; j < ss; ++j) {
                    float px = x + (i + 0.5f) * inv_ss;
                    float py = y + (j + 0.5f) * inv_ss; 

                    // calculate the barycentric coordinates
                    float alpha = ((x1 - px)*(y2 - py) - (x2 - px)*(y1 - py)) / area;
                    float beta  = ((x2 - px)*(y0 - py) - (x0 - px)*(y2 - py)) / area;
                    float gamma = 1 - alpha - beta;
                    if (alpha >= 0 && beta >= 0 && gamma >= 0) {
                    // 当前像素中心
                    float u = alpha * u0 + beta * u1 + gamma * u2;
                    float v = alpha * v0 + beta * v1 + gamma * v2;

                    // 右边一个像素的 uv（用于计算 du/dx, dv/dx）
                    float px_dx = px + 1;
                    float py_dx = py;
                    float alpha_dx = ((x1 - px_dx)*(y2 - py_dx) - (x2 - px_dx)*(y1 - py_dx)) / area;
                    float beta_dx  = ((x2 - px_dx)*(y0 - py_dx) - (x0 - px_dx)*(y2 - py_dx)) / area;
                    float gamma_dx = 1 - alpha_dx - beta_dx;
                    float u_dx = alpha_dx * u0 + beta_dx * u1 + gamma_dx * u2;
                    float v_dx = alpha_dx * v0 + beta_dx * v1 + gamma_dx * v2;

                    // 上方一个像素的 uv（用于计算 du/dy, dv/dy）
                    float px_dy = px;
                    float py_dy = py + 1;
                    float alpha_dy = ((x1 - px_dy)*(y2 - py_dy) - (x2 - px_dy)*(y1 - py_dy)) / area;
                    float beta_dy  = ((x2 - px_dy)*(y0 - py_dy) - (x0 - px_dy)*(y2 - py_dy)) / area;
                    float gamma_dy = 1 - alpha_dy - beta_dy;
                    float u_dy = alpha_dy * u0 + beta_dy * u1 + gamma_dy * u2;
                    float v_dy = alpha_dy * v0 + beta_dy * v1 + gamma_dy * v2;

                    // 填充 SampleParams
                    SampleParams sp;
                    sp.psm = psm;     // 点采样 or 双线性采样
                    sp.lsm = lsm;     // mipmap level 采样方式（L_ZERO/L_NEAREST/L_LINEAR）
                    sp.p_uv    = Vector2D(u, v);
                    sp.p_dx_uv = Vector2D(u_dx, v_dx);
                    sp.p_dy_uv = Vector2D(u_dy, v_dy);

                    // 从贴图采样颜色
                    Color color = tex.sample(sp);
                    // 写入 sample buffer
                    size_t sample_index = (y * width + x) * sample_rate + i * ss + j;
                    sample_buffer[sample_index] = color;
                  }
                }
            }
        }
    }
  }

  void RasterizerImp::set_sample_rate(unsigned int rate) {
    // TODO: Task 2: You may want to update this function for supersampling support

    this->sample_rate = rate;
    this->sample_buffer.resize(width * height * sample_rate, Color::White);
  }


  void RasterizerImp::set_framebuffer_target(unsigned char* rgb_framebuffer,
    size_t width, size_t height)
  {
    // TODO: Task 2: You may want to update this function for supersampling support

    this->width = width;
    this->height = height;
    this->rgb_framebuffer_target = rgb_framebuffer;
    this->sample_buffer.resize(width * height * sample_rate, Color::White);
  }


  void RasterizerImp::clear_buffers() {
    std::fill(rgb_framebuffer_target, rgb_framebuffer_target + 3 * width * height, 255);
    std::fill(sample_buffer.begin(), sample_buffer.end(), Color::White);
  }

  // This function is called at the end of rasterizing all elements of the
  // SVG file.  If you use a supersample buffer to rasterize SVG elements
  // for antialising, you could use this call to fill the target framebuffer
  // pixels from the supersample buffer data.
  //
  void RasterizerImp::resolve_to_framebuffer() {
    // TODO: Task 2: You will likely want to update this function for supersampling support
    for (int x = 0; x < (int)width; ++x) {
      for (int y = 0; y < (int)height; ++y) {
        Color col(0, 0, 0);
        size_t base_idx = (y * width + x) * sample_rate;
        // 对该像素的所有子采样求平均
        for (size_t i = 0; i < sample_rate; ++i) {
            col += sample_buffer[base_idx + i];
        }
        col *= (1.0f / (float)sample_rate); 
        for (int k = 0; k < 3; ++k) {
            this->rgb_framebuffer_target[3 * (y * width + x) + k] =
                std::min(255, std::max(0, int((&col.r)[k] * 255)));
        }
      }
    }
  }

  Rasterizer::~Rasterizer() { }


}// CGL
