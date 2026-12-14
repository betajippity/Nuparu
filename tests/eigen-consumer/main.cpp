#include <Eigen/Dense>

int main() {
    Eigen::Matrix3d matrix;
    matrix << 4, 1, 0,
              1, 3, 1,
              0, 1, 2;
    const Eigen::Vector3d expected(1, 2, 3);
    const Eigen::Vector3d solved = matrix.ldlt().solve(matrix * expected);
    return solved.isApprox(expected) ? 0 : 1;
}
