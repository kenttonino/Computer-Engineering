#include <GLFW/glfw3.h>
#include <stb/stb_easy_font.h>
#include "./types.h"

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

void box(float x, float y, float w, float h, const char *title, int on) {
  if (on) {
    glColor3f(0.10f, 0.20f, 0.30f);
  } else {
    glColor3f(0.04f, 0.04f, 0.06f);
  }
  quad(GL_QUADS, x, y, w, h);
  if (on) {
    glColor3f(0.3f, 0.8f, 1.0f);
  } else {
    glColor3f(0.45f, 0.45f, 0.5f);
  }

  quad(GL_LINE_LOOP, x, y, w, h);
  text(x + w/2, y + h + 8, 15, 1, title);
}

void polyline(const Point *p, int n) {
  glBegin(GL_LINE_STRIP);
  for (int i = 0; i < n; i++) {
    glVertex2f(p[i].x, p[i].y);
  }

  glEnd();
}

Point along(const Path *path, float f) {
  float total = 0;
  for (int i = 1; i < path->count; i++) {
    total += hypotf(path->point[i].x - path->point[i-1].x, path->point[i].y - path->point[i-1].y);
  }

  float d = f * total;
  for (int i = 1; i < path->count; i++) {
    float dx = path->point[i].x - path->point[i-1].x, dy = path->point[i].y - path->point[i-1].y;
    float len = hypotf(dx, dy);

    if (d <= len && len > 0) {
      return (Point){path->point[i-1].x + dx*d/len, path->point[i-1].y + dy*d/len};
    }

    d -= len;
  }

  return path->point[path->count - 1];
}
