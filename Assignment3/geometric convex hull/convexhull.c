/*name : mubarak malik
26k-0017
C code of convex geometric hull 
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int type;
    double x;
    double y;
} Dot;

typedef struct {
    int type;
    double x1, y1;
    double x2, y2;
} Line;

//  length of line :
double calculate_property(void *shape, int property_type) {
    Line *line = (Line *)shape;
    double x_diff = line->x2 - line->x1;
    double y_diff = line->y2 - line->y1;
    
    if (property_type == 0) {
        return sqrt(x_diff * x_diff + y_diff * y_diff);
    }
    return 0;
}

Line *compute_convex_hull(const Dot *points, int n, int *hull_edge_count) {
    Line *hull_lines = malloc(n * sizeof(Line));
    int left_point = 0;

    for (int i = 1; i < n; i++) {
        if (points[i].x < points[left_point].x) {
            left_point = i;
        }
    }

    int current_point = left_point;
    *hull_edge_count = 0;

    // for making convex hull :
    do {
        int next_point = (current_point + 1) % n;

        for (int i = 0; i < n; i++) {
            if (i == current_point) continue;

            double cross = (points[next_point].x - points[current_point].x) * (points[i].y - points[current_point].y) - 
                           (points[next_point].y - points[current_point].y) * (points[i].x - points[current_point].x);

            if (cross > 0) {
                next_point = i;
            }
        }

        hull_lines[*hull_edge_count].type = 1;
        hull_lines[*hull_edge_count].x1 = points[current_point].x;
        hull_lines[*hull_edge_count].y1 = points[current_point].y;
        hull_lines[*hull_edge_count].x2 = points[next_point].x;
        hull_lines[*hull_edge_count].y2 = points[next_point].y;

        *hull_edge_count = *hull_edge_count + 1;
        current_point = next_point;

    } while (current_point != left_point);

    return hull_lines;
}

int main() {
    FILE *file = fopen("points.txt", "r");
    int number_of_points;
    
    fscanf(file, "%d", &number_of_points);

    Dot *points = malloc(number_of_points * sizeof(Dot));

    // for reading points :
    for (int i = 0; i < number_of_points; i++) {
        fscanf(file, "%lf,%lf", &points[i].x, &points[i].y);
        points[i].type = 0;
    }
    fclose(file);

    int hull_edge_count;
    Line *hull_lines = compute_convex_hull(points, number_of_points, &hull_edge_count);

    double total_perimeter = 0;

    for (int i = 0; i < hull_edge_count; i++) {
        double line_length = calculate_property(&hull_lines[i], 0);

        printf("edge %d: (%.4lf, %.4lf) to (%.4lf, %.4lf) length = %.4lf\n", 
               i + 1, hull_lines[i].x1, hull_lines[i].y1, 
               hull_lines[i].x2, hull_lines[i].y2, line_length);

        total_perimeter += line_length;
    }

    printf("total perimeter = %.4lf\n", total_perimeter);

    free(points);
    free(hull_lines);

    return 0;
}