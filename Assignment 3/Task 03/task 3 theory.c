#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define DOT 1
#define LINE 2
#define TRIANGLE 3
#define RECTANGLE 4
#define AREA 1
#define PERIMETER 2
#define DISTANCE 3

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

struct rectangle {
    int type;
    float x, y, width, height;
};

float calculate_property(void *shapePtr, int propertyType) {
    int type = *(int*)shapePtr;
    float area = 0;
    float perimeter = 0;
    float distance = 0;
    if (type == DOT) {
        struct dot *d = (struct dot*)shapePtr;
        distance = sqrt(d->x * d->x + d->y * d->y);
        if (propertyType == DISTANCE)
            return distance;
         return 0;
    }
   else if (type == LINE) {
        struct line *l = (struct line*)shapePtr;
        float dx = l->x2 - l->x1;
        float dy = l->y2 - l->y1;
        perimeter = sqrt(dx * dx + dy * dy);
        if (propertyType == PERIMETER)
            return perimeter;
        return 0;
    }
   else if (type == TRIANGLE) {
         struct triangle *t = (struct triangle*)shapePtr;
         float a = sqrt(pow(t->x2 - t->x1, 2) +pow(t->y2 - t->y1, 2));
         float b = sqrt(pow(t->x3 - t->x2, 2) +pow(t->y3 - t->y2, 2));
         float c = sqrt(pow(t->x1 - t->x3, 2) +pow(t->y1 - t->y3, 2));
         perimeter = a + b + c;
		 area = fabs(t->x1 * (t->y2 - t->y3) +t->x2 * (t->y3 - t->y1) +t->x3 * (t->y1 - t->y2)) / 2.0;

        if (propertyType == AREA)
            return area;
        if (propertyType == PERIMETER)
            return perimeter;
        return 0;
    }
  else if (type == RECTANGLE) {
          struct rectangle *r = (struct rectangle*)shapePtr;
          area = r->width * r->height;
          perimeter = 2 * (r->width + r->height);
          distance = sqrt(r->x * r->x + r->y * r->y);
          if (propertyType == AREA)
            return area;
          if (propertyType == PERIMETER)
            return perimeter;
          if (propertyType == DISTANCE)
            return distance;
    }
 return 0;
}

int main() {
     struct dot *d = malloc(sizeof(struct dot));
    struct line *l = malloc(sizeof(struct line));
    struct triangle *t = malloc(sizeof(struct triangle));
    struct rectangle *r = malloc(sizeof(struct rectangle));

    if (d == NULL || l == NULL || t == NULL || r == NULL) {
        printf("Memory allocation failed!\n");
        free(d);
        free(l);
        free(t);
        free(r);
        return 1;
    }

    d->type = DOT;
    l->type = LINE;
    t->type = TRIANGLE;
    r->type = RECTANGLE;

    printf("Enter Dot coordinates (x y): ");
    scanf("%f %f", &d->x, &d->y);

    printf("Enter Line coordinates (x1 y1 x2 y2): ");
    scanf("%f %f %f %f", &l->x1, &l->y1,
          &l->x2, &l->y2);

    printf("Enter Triangle coordinates (x1 y1 x2 y2 x3 y3): ");
    scanf("%f %f %f %f %f %f",
          &t->x1, &t->y1, &t->x2, &t->y2,
          &t->x3, &t->y3);

    printf("Enter Rectangle (x y width height): ");
    scanf("%f %f %f %f",
          &r->x, &r->y, &r->width, &r->height);

    void *shapes[4];

    shapes[0] = d;
    shapes[1] = l;
    shapes[2] = t;
    shapes[3] = r;

    int types[4] = {DOT, LINE, TRIANGLE, RECTANGLE};

    for (int i = 0; i < 4; i++) {

        printf("\nShape %d:\n", types[i]);

        if (types[i] == DOT) {
            printf("Distance: %.2f\n",
                   calculate_property(shapes[i], DISTANCE));
        }

        else if (types[i] == LINE) {
            printf("Length: %.2f\n",
                   calculate_property(shapes[i], PERIMETER));
        }

        else if (types[i] == TRIANGLE) {
            printf("Area: %.2f\n",
                   calculate_property(shapes[i], AREA));

            printf("Perimeter: %.2f\n",
                   calculate_property(shapes[i], PERIMETER));
        }

        else if (types[i] == RECTANGLE) {
            printf("Area: %.2f\n",
                   calculate_property(shapes[i], AREA));

            printf("Perimeter: %.2f\n",
                   calculate_property(shapes[i], PERIMETER));

            printf("Distance: %.2f\n",
                   calculate_property(shapes[i], DISTANCE));
        }
    }

    free(d);
    free(l);
    free(t);
    free(r);

    return 0;
}

