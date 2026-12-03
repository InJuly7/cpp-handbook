# 源码知识点检索记录

扫描 `cutlass/` 的全部 C++ 源文件, 头文件和头文件模板: 2336 个文件, 65648617 字节.

采用全文词法检索, 屏蔽注释及字符串. 表内命中是候选线索, 已核对代表性代码的语言含义. CUDA 设备语法和运行时 API 留在参考源码范围, demo 只使用标准 C++ 和标准库.

[完整文件清单与哈希](source_features.json)记录扫描范围, 规则命中数和源码行号. 参考路径按本地目录定位; 学习示例按下面的 CPP 链接阅读.

| 特性 | 标准 | 候选文件数 | 代表性位置 | 独立 demo |
| --- | --- | --- | --- | --- |
| auto_deduction | c++11 | 641 | `cutlass/examples/03_visualize_layout/visualize_layout.cpp:129` | [auto_deduction.cpp](../advanced/cpp11/type_system/auto_deduction.cpp) |
| decltype | c++11 | 392 | `cutlass/examples/111_hopper_ssd/111_hopper_ssd.cu:305` | [decltype.cpp](../advanced/cpp11/type_system/decltype.cpp) |
| trailing_return | c++11 | 3 | `cutlass/examples/41_fused_multi_head_attention/gemm_kernel_utils.h:200` | [trailing_return.cpp](../advanced/cpp11/type_system/trailing_return.cpp) |
| type_aliases | c++11 | 1993 | `cutlass/examples/00_basic_gemm/basic_gemm.cu:89` | [type_aliases.cpp](../advanced/cpp11/type_system/type_aliases.cpp) |
| variadic_templates | c++11 | 87 | `cutlass/examples/111_hopper_ssd/collective/common.hpp:96` | [variadic_templates.cpp](../advanced/cpp11/metaprogramming/variadic_templates.cpp) |
| sizeof_pack | c++11 | 21 | `cutlass/include/cute/algorithm/tuple_algorithms.hpp:739` | [variadic_templates.cpp](../advanced/cpp11/metaprogramming/variadic_templates.cpp) |
| pack_expansion | c++11 | 109 | `cutlass/examples/111_hopper_ssd/collective/common.hpp:96` | [pack_expansion.cpp](../advanced/cpp11/metaprogramming/pack_expansion.cpp) |
| forwarding_references | c++11 | 17 | `cutlass/examples/common/gather_tensor.hpp:121` | [forwarding_references.cpp](../advanced/cpp11/object_model/forwarding_references.cpp) |
| perfect_forwarding | c++11 | 3 | `cutlass/examples/39_gemm_permute/gemm_permute.cu:287` | [perfect_forwarding.cpp](../advanced/cpp11/object_model/perfect_forwarding.cpp) |
| move_semantics | c++11 | 10 | `cutlass/include/cutlass/cuda_host_adapter.hpp:235` | [move_semantics.cpp](../advanced/cpp11/object_model/move_semantics.cpp) |
| inherited_constructors | c++11 | 15 | `cutlass/examples/113_hopper_gemm_activation_fusion/sm90_lin_comb_elt_act_scaled.hpp:232` | [inherited_constructors.cpp](../advanced/cpp11/object_model/inherited_constructors.cpp) |
| delegating_constructors | c++11 | 59 | `cutlass/examples/111_hopper_ssd/reference/reference_ssd.hpp:47` | [delegating_constructors.cpp](../advanced/cpp11/object_model/delegating_constructors.cpp) |
| default_member_initializers | c++11 | 467 | `cutlass/examples/10_planar_complex/planar_complex.cu:98` | [default_member_initializers.cpp](../advanced/cpp11/object_model/default_member_initializers.cpp) |
| expression_sfinae | c++11 | 1 | `cutlass/include/cute/util/type_traits.hpp:260` | [expression_sfinae.cpp](../advanced/cpp11/metaprogramming/expression_sfinae.cpp) |
| constexpr_function | c++11 | 780 | `cutlass/examples/07_volta_tensorop_gemm/volta_tensorop_gemm.cu:178` | [constexpr_function.cpp](../advanced/cpp11/constant_evaluation/constexpr_function.cpp) |
| static_assert | c++11 | 552 | `cutlass/examples/111_hopper_ssd/collective/common.hpp:53` | [static_assert.cpp](../advanced/cpp11/constant_evaluation/static_assert.cpp) |
| noexcept | c++11 | 14 | `cutlass/include/cute/arch/mma_sm100_desc.hpp:110` | [noexcept.cpp](../advanced/cpp11/object_model/noexcept.cpp) |
| scoped_enums | c++11 | 81 | `cutlass/examples/111_hopper_ssd/kernel/sm90_ssd_kernel_tma_warpspecialized.hpp:166` | [scoped_enums.cpp](../advanced/cpp11/type_system/scoped_enums.cpp) |
| nullptr | c++11 | 446 | `cutlass/examples/111_hopper_ssd/collective/sm90_ssd_epilogue.hpp:127` | [nullptr.cpp](../advanced/cpp11/type_system/nullptr.cpp) |
| defaulted_functions | c++11 | 87 | `cutlass/examples/13_two_tensor_op_fusion/kernel/b2b_gemm.h:170` | [defaulted_functions.cpp](../advanced/cpp11/object_model/defaulted_functions.cpp) |
| deleted_functions | c++11 | 19 | `cutlass/examples/77_blackwell_fmha/77_blackwell_fmha.cu:445` | [deleted_functions.cpp](../advanced/cpp11/object_model/deleted_functions.cpp) |
| override_final | c++11 | 10 | `cutlass/examples/91_fp4_gemv/91_fp4_gemv.cu:635` | [override_final.cpp](../advanced/cpp11/object_model/override_final.cpp) |
| alignment | c++11 | 95 | `cutlass/examples/111_hopper_ssd/collective/sm90_ssd_epilogue.hpp:87` | [alignment.cpp](../advanced/cpp11/type_system/alignment.cpp) |
| range_for | c++11 | 148 | `cutlass/examples/03_visualize_layout/register_layout.cu:110` | [range_for.cpp](../advanced/cpp11/type_system/range_for.cpp) |
| lambda_captures | c++11 | 208 | `cutlass/examples/03_visualize_layout/visualize_layout.h:179` | [lambda_captures.cpp](../advanced/cpp11/lambdas/lambda_captures.cpp) |
| initializer_list | c++11 | 1 | `cutlass/include/cutlass/conv/convnd_problem_shape.hpp:167` | [initializer_list.cpp](../advanced/cpp11/type_system/initializer_list.cpp) |
| list_initialization | c++11 | 40 | `cutlass/examples/113_hopper_gemm_activation_fusion/sm90_visitor_gated_act.hpp:431` | [list_initialization.cpp](../advanced/cpp11/type_system/list_initialization.cpp) |
| explicit_conversion | c++11 | 16 | `cutlass/include/cute/arch/mma_sm100_desc.hpp:476` | [explicit_conversion.cpp](../advanced/cpp11/object_model/explicit_conversion.cpp) |
| user_literals | c++11 | 6 | `cutlass/include/cute/numeric/integral_constant.hpp:450` | [user_literals.cpp](../advanced/cpp11/constant_evaluation/user_literals.cpp) |
| type_traits | c++11 | 8 | `cutlass/examples/111_hopper_ssd/collective/sm90_ssd_gemm_tma_warpspecialized.hpp:819` | [type_traits.cpp](../advanced/cpp11/metaprogramming/type_traits.cpp) |
| enable_if | c++11 | 1 | `cutlass/include/cute/util/type_traits.hpp:50` | [enable_if.cpp](../advanced/cpp11/metaprogramming/enable_if.cpp) |
| declval | c++11 | 2 | `cutlass/tools/util/include/cutlass/util/print_error.hpp:63` | [declval.cpp](../advanced/cpp11/metaprogramming/declval.cpp) |
| conditional_type | c++11 | 4 | `cutlass/examples/44_multi_gemm_ir_and_codegen/fixed_impl/epilogue/threadblock/default_bias_act_epilogue_tensor_op.h:104` | [conditional_type.cpp](../advanced/cpp11/metaprogramming/conditional_type.cpp) |
| integral_constant | c++11 | 14 | `cutlass/examples/41_fused_multi_head_attention/gemm_kernel_utils.h:58` | [integral_constant.cpp](../advanced/cpp11/metaprogramming/integral_constant.cpp) |
| std_array | c++11 | 11 | `cutlass/include/cutlass/transform/kernel/sparse_gemm_compressor.hpp:185` | [std_array.cpp](../advanced/cpp11/library/std_array.cpp) |
| std_tuple | c++11 | 5 | `cutlass/test/unit/cute/ampere/cooperative_copy.cu:225` | [std_tuple.cpp](../advanced/cpp11/library/std_tuple.cpp) |
| unique_ptr | c++11 | 13 | `cutlass/examples/03_visualize_layout/register_layout.cu:50` | [unique_ptr.cpp](../advanced/cpp11/library/unique_ptr.cpp) |
| std_function | c++11 | 2 | `cutlass/tools/profiler/include/cutlass/profiler/operation_profiler.h:210` | [std_function.cpp](../advanced/cpp11/library/std_function.cpp) |
| unordered_containers | c++11 | 12 | `cutlass/examples/24_gemm_grouped/gemm_grouped.cu:142` | [unordered_containers.cpp](../advanced/cpp11/library/unordered_containers.cpp) |
| duration | c++11 | 3 | `cutlass/examples/24_gemm_grouped/gemm_grouped.cu:1324` | [duration.cpp](../advanced/cpp11/library/duration.cpp) |
| random_engine | c++11 | 12 | `cutlass/examples/113_hopper_gemm_activation_fusion/113_hopper_grouped_gemm_fused_act.cu:374` | [random_engine.cpp](../advanced/cpp11/library/random_engine.cpp) |
| mutex | c++11 | 1 | `cutlass/include/cutlass/arch/synclog.hpp:59` | [mutex.cpp](../advanced/cpp11/library/mutex.cpp) |
| thread_local | c++11 | 1 | `cutlass/include/cutlass/detail/helper_macros.hpp:193` | [thread_local.cpp](../advanced/cpp11/object_model/thread_local.cpp) |
| string_conversions | c++11 | 18 | `cutlass/examples/39_gemm_permute/gemm_permute.cu:411` | [string_conversions.cpp](../advanced/cpp11/library/string_conversions.cpp) |
| return_deduction | c++14 | 248 | `cutlass/examples/111_hopper_ssd/111_hopper_ssd.cu:146` | [return_deduction.cpp](../advanced/cpp14/type_system/return_deduction.cpp) |
| decltype_auto | c++14 | 12 | `cutlass/include/cute/algorithm/functional.hpp:47` | [decltype_auto.cpp](../advanced/cpp14/type_system/decltype_auto.cpp) |
| generic_lambda | c++14 | 108 | `cutlass/examples/113_hopper_gemm_activation_fusion/113_hopper_gemm_fused_act.cu:338` | [generic_lambda.cpp](../advanced/cpp14/lambdas/generic_lambda.cpp) |
| init_capture | c++14 | 10 | `cutlass/include/cutlass/epilogue/collective/default_epilogue_array.hpp:182` | [init_capture.cpp](../advanced/cpp14/lambdas/init_capture.cpp) |
| variable_templates | c++14 | 25 | `cutlass/examples/77_blackwell_fmha/collective/fmha_fusion.hpp:249` | [variable_templates.cpp](../advanced/cpp14/metaprogramming/variable_templates.cpp) |
| integer_sequence | c++14 | 2 | `cutlass/test/unit/cute/core/tuple.cpp:326` | [integer_sequence.cpp](../advanced/cpp14/metaprogramming/integer_sequence.cpp) |
| trait_aliases | c++14 | 24 | `cutlass/examples/61_hopper_gemm_with_topk_and_softmax/61_hopper_gemm_with_topk_and_softmax.cu:132` | [trait_aliases.cpp](../advanced/cpp14/metaprogramming/trait_aliases.cpp) |
| make_unique | c++14 | 5 | `cutlass/examples/77_blackwell_fmha/77_blackwell_fmha.cu:642` | [make_unique.cpp](../advanced/cpp14/library/make_unique.cpp) |
| binary_literals | c++14 | 21 | `cutlass/include/cute/atom/copy_traits_sm90_tma.hpp:797` | [binary_literals.cpp](../advanced/cpp14/constant_evaluation/binary_literals.cpp) |
| digit_separators | c++14 | 6 | `cutlass/examples/77_blackwell_fmha/kernel/sm100_fmha_bwd_kernel_tma_warpspecialized.hpp:77` | [digit_separators.cpp](../advanced/cpp14/constant_evaluation/digit_separators.cpp) |
| relaxed_constexpr | c++14 | 7 | `cutlass/examples/41_fused_multi_head_attention/debug_utils.h:90` | [relaxed_constexpr.cpp](../advanced/cpp14/constant_evaluation/relaxed_constexpr.cpp) |
| deprecated_attribute | c++14 | 10 | `cutlass/include/cute/algorithm/copy.hpp:90` | [deprecated_attribute.cpp](../advanced/cpp14/attributes/deprecated_attribute.cpp) |
| if_constexpr | c++17 | 339 | `cutlass/examples/111_hopper_ssd/111_hopper_ssd.cu:193` | [if_constexpr.cpp](../advanced/cpp17/metaprogramming/if_constexpr.cpp) |
| fold_expression | c++17 | 9 | `cutlass/include/cute/algorithm/tuple_algorithms.hpp:273` | [fold_expression.cpp](../advanced/cpp17/metaprogramming/fold_expression.cpp) |
| auto_nttp | c++17 | 8 | `cutlass/examples/77_blackwell_fmha/kernel/fmha_options.hpp:38` | [auto_nttp.cpp](../advanced/cpp17/metaprogramming/auto_nttp.cpp) |
| structured_bindings | c++17 | 216 | `cutlass/examples/111_hopper_ssd/111_hopper_ssd.cu:313` | [structured_bindings.cpp](../advanced/cpp17/type_system/structured_bindings.cpp) |
| class_template_deduction | c++17 | 170 | `cutlass/examples/111_hopper_ssd/collective/common.hpp:114` | [class_template_deduction.cpp](../advanced/cpp17/type_system/class_template_deduction.cpp) |
| inline_variables | c++17 | 8 | `cutlass/examples/93_blackwell_low_latency_gqa/tgv_gqa.cuh:339` | [inline_variables.cpp](../advanced/cpp17/object_model/inline_variables.cpp) |
| nested_namespaces | c++17 | 360 | `cutlass/examples/111_hopper_ssd/collective/common.hpp:37` | [nested_namespaces.cpp](../advanced/cpp17/object_model/nested_namespaces.cpp) |
| nodiscard | c++17 | 1 | `cutlass/include/cutlass/gemm/kernel/sm100_tile_scheduler_group.hpp:291` | [nodiscard.cpp](../advanced/cpp17/attributes/nodiscard.cpp) |
| maybe_unused | c++17 | 139 | `cutlass/examples/111_hopper_ssd/reference/reference_ssd_cumsum.hpp:123` | [maybe_unused.cpp](../advanced/cpp17/attributes/maybe_unused.cpp) |
| void_t | c++17 | 3 | `cutlass/include/cutlass/epilogue/thread/linear_combination_bias_elementwise.h:76` | [void_t.cpp](../advanced/cpp17/metaprogramming/void_t.cpp) |
| logical_traits | c++17 | 1 | `cutlass/test/unit/cute/cooperative_gemm_common.hpp:629` | [logical_traits.cpp](../advanced/cpp17/metaprogramming/logical_traits.cpp) |
| trait_variables | c++17 | 46 | `cutlass/examples/113_hopper_gemm_activation_fusion/gated_stride.hpp:63` | [trait_variables.cpp](../advanced/cpp17/metaprogramming/trait_variables.cpp) |
| optional | c++17 | 5 | `cutlass/tools/library/include/cutlass/library/descriptions.h:293` | [optional.cpp](../advanced/cpp17/library/optional.cpp) |
| variant | c++17 | 1 | `cutlass/tools/library/src/conv_operation_3x.hpp:327` | [variant.cpp](../advanced/cpp17/library/variant.cpp) |

本次 C++20, C++23 和 C++26 规则均无命中. 已有基础知识通过 demo 的先修链接复用.

重新检索: `python3 tools/scan_cpp_features.py cutlass --index index.json --output reports/source_features.json`.
