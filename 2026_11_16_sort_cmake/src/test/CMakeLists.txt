include(GoogleTest)
set(algorithms
    bubble_sort_classic
    bubble_early
    bubble_last
    shaker
    shaker_last
    odd_even
    comb
    selection
    insertion
    binary_insertion
    shell
    quick
    merge
    heap
    intro
    msd
    lsd
)
foreach(name IN LISTS algorithms)
    add_executable(test_${name} test_${name}.cpp)
    target_link_libraries(test_${name} PRIVATE sort GTest::gtest_main)
    gtest_discover_tests(test_${name})
endforeach()
