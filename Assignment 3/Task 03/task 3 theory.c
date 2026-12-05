#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Shape type tags */
#define DOT        0
#define LINE       1
#define TRIANGLE   2
#define SQUARE     3
#define RECTANGLE  4

/* Property types */
#define AREA       1
#define PERIMETER  2
#define DISTANCE   3

struct dot {
    int type;
    float x, y;
};

struct line {
    int type;
    float x1, y1, x2, y2;
};

struct triangle {
    int type;
    float x1, y1, x2, y2, x3, y3;
};

struct square {
    int type;
    float x, y, side;
};

struct rectangle {
    int type;
    float x, y, width, height;
};

/* Reads one number; keeps asking until the input is valid */
float readFloat(const char *prompt) {
    float value;
    int result;
    int c;

    while (1) {
        printf("%s", prompt);
        result = scanf("%f", &value);

        if (result == 1)
            return value;

        if (result == EOF) {
            printf("\nInput ended unexpectedly.\n");
            exit(1);
        }

        printf("Invalid input, please enter a number.\n");
        while ((c = getchar()) != '\n' && c != EOF)
            ;   /* discard the bad input */
    }
}

float calculateProperty(void *shapePtr, int propertyType) {
    int type = *(int *)shapePtr;   /* read the common first member */

    switch (type) {
    case DOT: {
        struct dot *d = (struct dot *)shapePtr;
        if (propertyType == DISTANCE)
            return sqrtf(d->x * d->x + d->y * d->y);
        return 0;                  /* a dot has no area or perimeter */
    }
    case LINE: {
        struct line *l = (struct line *)shapePtr;
        float dx = l->x2 - l->x1;
        float dy = l->y2 - l->y1;
        float mx = (l->x1 + l->x2) / 2.0f;
        float my = (l->y1 + l->y2) / 2.0f;
        if (propertyType == PERIMETER)   /* length */
            return sqrtf(dx * dx + dy * dy);
        if (propertyType == DISTANCE)    /* midpoint to origin */
            return sqrtf(mx * mx + my * my);
        return 0;                  /* a line has no area */
    }
    case TRIANGLE: {
        struct triangle *t = (struct triangle *)shapePtr;
        if (propertyType == AREA) {
            return fabsf(t->x1 * (t->y2 - t->y3) +
                         t->x2 * (t->y3 - t->y1) +
                         t->x3 * (t->y1 - t->y2)) / 2.0f;
        }
        if (propertyType == PERIMETER) {
            float a = sqrtf((t->x2 - t->x1) * (t->x2 - t->x1) +
                            (t->y2 - t->y1) * (t->y2 - t->y1));
            float b = sqrtf((t->x3 - t->x2) * (t->x3 - t->x2) +
                            (t->y3 - t->y2) * (t->y3 - t->y2));
            float c = sqrtf((t->x1 - t->x3) * (t->x1 - t->x3) +
                            (t->y1 - t->y3) * (t->y1 - t->y3));
            return a + b + c;
        }
        if (propertyType == DISTANCE) {  /* centroid to origin */
            float cx = (t->x1 + t->x2 + t->x3) / 3.0f;
            float cy = (t->y1 + t->y2 + t->y3) / 3.0f;
            return sqrtf(cx * cx + cy * cy);
        }
        return 0;
    }
    case SQUARE: {
        struct square *s = (struct square *)shapePtr;
        if (propertyType == AREA)
            return s->side * s->side;
        if (propertyType == PERIMETER)
            return 4 * s->side;
        if (propertyType == DISTANCE)
            return sqrtf(s->x * s->x + s->y * s->y);
        return 0;
    }
    case RECTANGLE: {
        struct rectangle *r = (struct rectangle *)shapePtr;
        if (propertyType == AREA)
            return r->width * r->height;
        if (propertyType == PERIMETER)
            return 2 * (r->width + r->height);
        if (propertyType == DISTANCE)
            return sqrtf(r->x * r->x + r->y * r->y);
        return 0;
    }
    default:
        return 0;                  /* unknown shape */
    }
}

const char *shapeName(void *shapePtr) {
    switch (*(int *)shapePtr) {
    case DOT:       return "Dot";
    case LINE:      return "Line";
    case TRIANGLE:  return "Triangle";
    case SQUARE:    return "Square";
    case RECTANGLE: return "Rectangle";
    default:        return "Unknown";
    }
}

int main(void) {
    struct dot       *d = malloc(sizeof(struct dot));
    struct line      *l = malloc(sizeof(struct line));
    struct triangle  *t = malloc(sizeof(struct triangle));
    struct square    *s = malloc(sizeof(struct square));
    struct rectangle *r = malloc(sizeof(struct rectangle));

    if (!d || !l || !t || !s || !r) {
        printf("Memory allocation failed!\n");
        free(d); free(l); free(t); free(s); free(r);
        return 1;
    }

    d->type = DOT;
    l->type = LINE;
    t->type = TRIANGLE;
    s->type = SQUARE;
    r->type = RECTANGLE;

    printf("=== Dot ===\n");
    d->x = readFloat("Enter x: ");
    d->y = readFloat("Enter y: ");

    printf("\n=== Line ===\n");
    l->x1 = readFloat("Enter x1: ");
    l->y1 = readFloat("Enter y1: ");
    l->x2 = readFloat("Enter x2: ");
    l->y2 = readFloat("Enter y2: ");

    printf("\n=== Triangle ===\n");
    t->x1 = readFloat("Enter x1: ");
    t->y1 = readFloat("Enter y1: ");
    t->x2 = readFloat("Enter x2: ");
    t->y2 = readFloat("Enter y2: ");
    t->x3 = readFloat("Enter x3: ");
    t->y3 = readFloat("Enter y3: ");

    printf("\n=== Square ===\n");
    s->x    = readFloat("Enter x: ");
    s->y    = readFloat("Enter y: ");
    s->side = readFloat("Enter side: ");

    printf("\n=== Rectangle ===\n");
    r->x      = readFloat("Enter x: ");
    r->y      = readFloat("Enter y: ");
    r->width  = readFloat("Enter width: ");
    r->height = readFloat("Enter height: ");

    void *shapes[5] = { d, l, t, s, r };

    for (int i = 0; i < 5; i++) {
        printf("\n%s:\n", shapeName(shapes[i]));
        printf("  Area:                %.2f\n", calculateProperty(shapes[i], AREA));
        printf("  Perimeter/Length:    %.2f\n", calculateProperty(shapes[i], PERIMETER));
        printf("  Distance from (0,0): %.2f\n", calculateProperty(shapes[i], DISTANCE));
    }

    free(d); free(l); free(t); free(s); free(r);
    return 0;
}
