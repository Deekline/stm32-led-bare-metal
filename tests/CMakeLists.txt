add_executable(sanity_test sanity_test.c)

# Host tests run natively, so unlike src/ (cross-compiled, no OS to
# instrument) we can actually catch memory bugs and UB at runtime here.
target_compile_options(sanity_test PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer -g)
target_link_options(sanity_test PRIVATE -fsanitize=address,undefined)

add_test(NAME sanity_test COMMAND sanity_test)
