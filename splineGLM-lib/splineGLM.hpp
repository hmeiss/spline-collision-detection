#ifndef SPLINE_GLM_HPP
#define SPLINE_GLM_HPP

/*
*       // Example of use
*       std::vector<glm::vec3> points;
*       std::ifstream iFile("pathTo/controlPointsFile.txt");
*       float x, y, z;
*       while (!iFile.eof()) {
*           iFile >> x >> y >> z;
*           points.push_back(glm::vec3(x, y, z));
*       }
*       std::vector<Spline3glm> splinesGlm;
*
*       int numSplinesGlm = genSplines(points.size(), points.data(), splinesGlm);
*
*       for(unsigned int i = 0; i < numSplines; i++){
*           for(float t = 0.0f; t <= 1.0f; t += deltaT){
*               glm::vec3 intrPoint = interpolationInSpline(splinesGlm[i], t);
*           }
*       }
*/

#include <vector>
#include <glad/gl.h>
#include <glm/glm.hpp>

// struct to represent coeficients for a spline beetwen two control points. For spline in 3-dimensions
struct Spline3glm{
    glm::vec4 Bx;
    glm::vec4 By;
    glm::vec4 Bz;
};

glm::vec4 genPolynomialWeights(float t){
    float s  = 1.0f - t;
    float t2 = t * t;
    float t3 = t2 * t;
    float s2 = s * s;
    float s3 = s2 * s;
    return glm::vec4(s3, 3.0f * s2 * t, 3.0f * s * t2, t3);
}

// Get a position in the spline, for a given t: 1 <= t >= 0
glm::vec3 interpolationInSpline(const Spline3glm& spline, float t){
    glm::vec4 w  = genPolynomialWeights(t);
    return glm::vec3(glm::dot(spline.Bx, w), glm::dot(spline.By, w), glm::dot(spline.Bz, w));
}

Spline3glm fixTranspose(const glm::vec3& p0, const glm::vec3& p1, const glm::vec3& p2, const glm::vec3& p3) {
    return Spline3glm {
        glm::vec4(p0.x, p1.x, p2.x, p3.x),
        glm::vec4(p0.y, p1.y, p2.y, p3.y),
        glm::vec4(p0.z, p1.z, p2.z, p3.z)
    };
}

// Generate Spline between p1 and p2, using p0 and p3 to have tangent continuity
Spline3glm splineSection(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, float tension){
    float s = (1.0f - tension) * (1.0f / 6.0f);
    glm::vec3 pb1 = p1 + s * (p2 - p0);
    glm::vec3 pb2 = p2 - s * (p3 - p1);
    return fixTranspose(p1, pb1, pb2, p2);
}

// Generate a std::vector<Spline3glm> with numPoints -1 splines.
// For the glm::vec3 p[] control points. p[0, 1, 2, ... numPoints-1]. For numPoints >= 3
int genSplines(int numPoints, const glm::vec3 p[],std::vector<Spline3glm> &splines, float tension = 0.0f){
    // When tension = 0, the this is Catmull-Rom, otherwise is Bézier.
    // Reference: https://pomax.github.io/bezierinfo/#catmullconv
    splines.push_back(splineSection(p[0], p[0], p[1], p[2], tension));
    for (int i = 0; i < numPoints - 3; i++) {
        splines.push_back(splineSection(p [i], p[i +1], p[2 +i], p[3 +i], tension));
    }
    int i1 = numPoints - 3;
    splines.push_back(splineSection(p[i1], p[i1 + 1], p[i1 + 2], p[i1 + 2], tension));
    return splines.size();
}
#endif // SPLINE_GLM_HPP