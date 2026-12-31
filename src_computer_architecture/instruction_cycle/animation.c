#include <GLFW/glfw3.h>
#include <stb/stb_easy_font.h>

// The drawing part of text.
float text_width(const char *s, float h) {
  return stb_easy_font_width((char *)s) * h / 8.0f;
}

// The stb_easy_font emits quads in y-down coordinates, 16 bytes per vertex.
void text(float x, float y, float h, int centered, const char *s) {
  static char vbuf[64 * 1024];
  float k = h / 8.0f;
  if (centered) {
    x -= text_width(s, h) / 2;
  }

  int n = stb_easy_font_print(0, 0, (char *)s, NULL, vbuf, sizeof vbuf);
  glPushMatrix();
  glTranslatef(x, y + 7 * k, 0);
  glScalef(k, -k, 1);
  glEnableClientState(GL_VERTEX_ARRAY);
  glVertexPointer(2, GL_FLOAT, 16, vbuf);
  glDrawArrays(GL_QUADS, 0, n * 4);
  glDisableClientState(GL_VERTEX_ARRAY);
  glPopMatrix();
}

void quad(GLenum mode, float x, float y, float w, float h) {
  glBegin(mode);
  glVertex2f(x, y);
  glVertex2f(x+w, y);
  glVertex2f(x+w, y+h);
  glVertex2f(x, y+h);
  glEnd();
}
