#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp> // mostly for 4x4 helpers
#include <cmath>

struct DeltaTransform2D {
    glm::vec2 translation{0.0f, 0.0f};
    glm::vec2 scale{1.0f, 1.0f};
    float rotation_rad = 0.0f;
    bool toggle_reflect_x = false;
    bool toggle_reflect_y = false;
};


struct Transform2D {
    private:

    mutable glm::mat3 cached_matrix;
    mutable bool dirty = true;
    
    public:
    // The transformations must be float based: rotation and scale would break otherwise
    glm::vec2 translation{0.0f, 0.0f};
    glm::vec2 scale{1.0f, 1.0f};
    float rotation_rad = 0.0f;
    bool reflect_x = false;
    bool reflect_y = false;

    
    glm::mat3 matrix() const {
        if (dirty) {
            float sx = scale.x * (reflect_x ? -1.0f : 1.0f);
            float sy = scale.y * (reflect_y ? -1.0f : 1.0f);

            float c = std::cos(rotation_rad);
            float s = std::sin(rotation_rad);

            glm::mat3 S(
                sx, 0.0f, 0.0f,
                0.0f, sy, 0.0f,
                0.0f, 0.0f, 1.0f
            );

            glm::mat3 R(
                c,  s, 0.0f,
                -s,  c, 0.0f,
                0.0f, 0.0f, 1.0f
            );

            glm::mat3 T(
                1.0f, 0.0f, 0.0f,
                0.0f, 1.0f, 0.0f,
                translation.x, translation.y, 1.0f
            );

            cached_matrix = T * R * S;
            dirty = false;
        }

        
        return cached_matrix;
    }

    void accept_delta_transform(DeltaTransform2D& t) {
        translation += t.translation;
        scale *= t.scale;
        rotation_rad += t.rotation_rad;
        reflect_x = (t.toggle_reflect_x) ? !reflect_x : reflect_x;
        reflect_y = (t.toggle_reflect_y) ? !reflect_y : reflect_y;
        dirty = true;
    }

    void translate(float dx, float dy) {
        translation.x += dx;
        translation.y += dy;
        dirty = true;
    }

    void set_translation(float x, float y) {
        translation = {x, y};
        dirty = true;
    }

    void rotate(float delta_rad) {
        rotation_rad += delta_rad;
        dirty = true;
    }

    void set_rotation(float rad) {
        rotation_rad = rad;
        dirty = true;
    }

    void scale_by(float sx, float sy) {
        scale.x *= sx;
        scale.y *= sy;
        dirty = true;
    }

    void set_scale(float sx, float sy) {
        scale = {sx, sy};
        dirty = true;
    }

    void toggle_reflect_x() {
        reflect_x = !reflect_x;
        dirty = true;
    }

    void toggle_reflect_y() {
        reflect_y = !reflect_y;
        dirty = true;
    }

};

// Applies to a vector2 the transformation
inline glm::vec2 transform_point(const Transform2D& t, const glm::vec2& p_local) {
    glm::vec3 p = t.matrix() * glm::vec3(p_local, 1.0f);
    return {p.x, p.y};
}


inline glm::ivec2 round_transform_point(const glm::vec2& p) {
    return {static_cast<int>(std::lround(p.x)), static_cast<int>(std::lround(p.y))};
}





struct CircleTransform2D : Transform2D {
    int radius_uniform() const {
        float avg_scale = (std::abs(scale.x) + std::abs(scale.y)) / 2.0f;
        return static_cast<int>(std::lround(avg_scale));
    }
    
    float radius_uniform_exact() const {
        return (std::abs(scale.x) + std::abs(scale.y)) / 2.0f;
    }
};
