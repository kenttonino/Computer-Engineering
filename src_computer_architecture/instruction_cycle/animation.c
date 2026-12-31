#include <stb/stb_easy_font.h>

float text_width(const char *s, float h) {
  return stb_easy_font_width((char *)s) * h / 8.0f;
}
