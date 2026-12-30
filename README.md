# Path Tracer

## Description
Guided by https://raytracing.github.io/.

## Optimizations, Benchmarking

#### Optimization 1: Bounding Volume Hierarchy (BVH)
Description: A naive ray tracer will shoot a ray through a pixel and test if it intersects with all objects in the scene. We want to reduce the number of tests. This optimization strategy groups close objects together and places a box that surrounds them. Then, the ray has to test whether it intersects with the box: if it does not, it does not need to test intersection with any object inside it! (Though, if it does, it still needs to check.) We can use this strategy recursively to create a binary tree, where each node represents a bounding volume, and its children are also other bounding volumes. (The leaves, however, should be actual objecs to be rendered). This way, we can reduce the amount of tests from O(n) (All objects in the scene) to O(logn) (Average case. The worst case is still O(n)).

#### Benchmark
Scene A:
* No BVH: 2min, 4s, 139ms
* BVH: 11s, 450ms
