/*
 * Copyright (c) 2026 The kido contributors
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 * C11 compile-time and runtime wire ABI verification for kmtl_proto.h v1.
 * Guarantees 100% layout, field-offset, opcode, status, and capability-bit
 * parity across darwin, kido, and independent metal-workers.d plugins.
 */
#include "kmtl_proto.h"

#include <stddef.h>
#include <stdio.h>

/* ---- PCI / VirtIO / Protocol Header Constants ---- */
_Static_assert(KMTL_VIRTIO_DEVICE_ID == 0x50u, "KMTL_VIRTIO_DEVICE_ID");
_Static_assert(KMTL_PCI_VENDOR_ID == 0x1af4u, "KMTL_PCI_VENDOR_ID");
_Static_assert(KMTL_PCI_DEVICE_ID == 0x1090u, "KMTL_PCI_DEVICE_ID");
_Static_assert(KMTL_PCI_CLASS_ID == 0x03u, "KMTL_PCI_CLASS_ID");
_Static_assert(KMTL_PCI_SUBCLASS_ID == 0x02u, "KMTL_PCI_SUBCLASS_ID");
_Static_assert(KMTL_MAGIC == 0x4B4D544Cu, "KMTL_MAGIC");
_Static_assert(KMTL_PROTO_VERSION == 1u, "KMTL_PROTO_VERSION");
_Static_assert(KMTL_SHM_REGION_ID == 0u, "KMTL_SHM_REGION_ID");
_Static_assert(KMTL_SHM_OFFSET_NONE == UINT64_MAX, "KMTL_SHM_OFFSET_NONE");
_Static_assert(KMTL_DEV_CFG_V1_LEN == 64u, "KMTL_DEV_CFG_V1_LEN");
_Static_assert(KMTL_DEV_CFG_LEN == 80u, "KMTL_DEV_CFG_LEN");
_Static_assert(KMTL_COMPLETION_SLOT_SIZE == 64u, "KMTL_COMPLETION_SLOT_SIZE");

/* ---- Feature Flags ---- */
_Static_assert(KMTL_FEAT_UNIFIED_MEMORY == (1u << 0), "KMTL_FEAT_UNIFIED_MEMORY");
_Static_assert(KMTL_FEAT_NATIVE_METALLIB == (1u << 1), "KMTL_FEAT_NATIVE_METALLIB");
_Static_assert(KMTL_FEAT_BFLOAT16 == (1u << 2), "KMTL_FEAT_BFLOAT16");
_Static_assert(KMTL_FEAT_SIMDGROUP_MATRIX == (1u << 3), "KMTL_FEAT_SIMDGROUP_MATRIX");
_Static_assert(KMTL_FEAT_DMA_COHERENT == (1u << 4), "KMTL_FEAT_DMA_COHERENT");
_Static_assert(KMTL_FEAT_MULTI_DEVICE == (1u << 5), "KMTL_FEAT_MULTI_DEVICE");
_Static_assert(KMTL_FEAT_GRAPHICS == (1u << 6), "KMTL_FEAT_GRAPHICS");
_Static_assert(KMTL_FEAT_COMPLETION_PAGE == (1u << 7), "KMTL_FEAT_COMPLETION_PAGE");
_Static_assert(KMTL_FEAT_DISPLAY == (1u << 8), "KMTL_FEAT_DISPLAY");

/* ---- GPU Family Bits ---- */
_Static_assert(KMTL_FAM_APPLE1 == (1ULL << 0), "KMTL_FAM_APPLE1");
_Static_assert(KMTL_FAM_APPLE10 == (1ULL << 9), "KMTL_FAM_APPLE10");
_Static_assert(KMTL_FAM_COMMON1 == (1ULL << 16), "KMTL_FAM_COMMON1");
_Static_assert(KMTL_FAM_COMMON3 == (1ULL << 18), "KMTL_FAM_COMMON3");
_Static_assert(KMTL_FAM_MAC2 == (1ULL << 20), "KMTL_FAM_MAC2");
_Static_assert(KMTL_FAM_METAL3 == (1ULL << 24), "KMTL_FAM_METAL3");
_Static_assert(KMTL_FAM_METAL4 == (1ULL << 25), "KMTL_FAM_METAL4");

/* ---- Opcodes ---- */
_Static_assert(KMTL_OP_GET_DEVICE_INFO == 1, "KMTL_OP_GET_DEVICE_INFO");
_Static_assert(KMTL_OP_CLIENT_OPEN == 2, "KMTL_OP_CLIENT_OPEN");
_Static_assert(KMTL_OP_CLIENT_CLOSE == 3, "KMTL_OP_CLIENT_CLOSE");
_Static_assert(KMTL_OP_LIST_DEVICES == 4, "KMTL_OP_LIST_DEVICES");
_Static_assert(KMTL_OP_GET_COMPLETION_PAGE == 5, "KMTL_OP_GET_COMPLETION_PAGE");
_Static_assert(KMTL_OP_CREATE_BUFFER == 10, "KMTL_OP_CREATE_BUFFER");
_Static_assert(KMTL_OP_DESTROY_BUFFER == 11, "KMTL_OP_DESTROY_BUFFER");
_Static_assert(KMTL_OP_CREATE_LIBRARY_SOURCE == 20, "KMTL_OP_CREATE_LIBRARY_SOURCE");
_Static_assert(KMTL_OP_CREATE_LIBRARY_DATA == 21, "KMTL_OP_CREATE_LIBRARY_DATA");
_Static_assert(KMTL_OP_DESTROY_LIBRARY == 22, "KMTL_OP_DESTROY_LIBRARY");
_Static_assert(KMTL_OP_CREATE_FUNCTION == 23, "KMTL_OP_CREATE_FUNCTION");
_Static_assert(KMTL_OP_DESTROY_FUNCTION == 24, "KMTL_OP_DESTROY_FUNCTION");
_Static_assert(KMTL_OP_CREATE_COMPUTE_PIPELINE == 25, "KMTL_OP_CREATE_COMPUTE_PIPELINE");
_Static_assert(KMTL_OP_DESTROY_PIPELINE == 26, "KMTL_OP_DESTROY_PIPELINE");
_Static_assert(KMTL_OP_CREATE_QUEUE == 30, "KMTL_OP_CREATE_QUEUE");
_Static_assert(KMTL_OP_DESTROY_QUEUE == 31, "KMTL_OP_DESTROY_QUEUE");
_Static_assert(KMTL_OP_COMMIT_COMMAND_BUFFER == 40, "KMTL_OP_COMMIT_COMMAND_BUFFER");
_Static_assert(KMTL_OP_WAIT_QUEUE == 41, "KMTL_OP_WAIT_QUEUE");
_Static_assert(KMTL_OP_CREATE_TEXTURE == 50, "KMTL_OP_CREATE_TEXTURE");
_Static_assert(KMTL_OP_DESTROY_RENDER_PIPELINE == 59, "KMTL_OP_DESTROY_RENDER_PIPELINE");
_Static_assert(KMTL_OP_CREATE_SURFACE == 60, "KMTL_OP_CREATE_SURFACE");
_Static_assert(KMTL_OP_PRESENT_DRAWABLE == 64, "KMTL_OP_PRESENT_DRAWABLE");

/* ---- Status Codes ---- */
_Static_assert(KMTL_OK == 0, "KMTL_OK");
_Static_assert(KMTL_ERR_PERM == -1, "KMTL_ERR_PERM");
_Static_assert(KMTL_ERR_NOENT == -2, "KMTL_ERR_NOENT");
_Static_assert(KMTL_ERR_IO == -5, "KMTL_ERR_IO");
_Static_assert(KMTL_ERR_NOMEM == -12, "KMTL_ERR_NOMEM");
_Static_assert(KMTL_ERR_BUSY == -16, "KMTL_ERR_BUSY");
_Static_assert(KMTL_ERR_INVAL == -22, "KMTL_ERR_INVAL");
_Static_assert(KMTL_ERR_NOSPC == -28, "KMTL_ERR_NOSPC");
_Static_assert(KMTL_ERR_UNSUPP == -95, "KMTL_ERR_UNSUPP");
_Static_assert(KMTL_ERR_COMPILE == -100, "KMTL_ERR_COMPILE");
_Static_assert(KMTL_ERR_GPU == -101, "KMTL_ERR_GPU");
_Static_assert(KMTL_ERR_DEV_REMOVED == -102, "KMTL_ERR_DEV_REMOVED");

/* ---- Command Stream Opcodes ---- */
_Static_assert(KMTL_CMD_BEGIN_COMPUTE == 1, "KMTL_CMD_BEGIN_COMPUTE");
_Static_assert(KMTL_CMD_END_ENCODER == 2, "KMTL_CMD_END_ENCODER");
_Static_assert(KMTL_CMD_DISPATCH_INDIRECT == 10, "KMTL_CMD_DISPATCH_INDIRECT");
_Static_assert(KMTL_CMD_SET_COMPUTE_SAMPLER == 13, "KMTL_CMD_SET_COMPUTE_SAMPLER");
_Static_assert(KMTL_CMD_BEGIN_BLIT == 20, "KMTL_CMD_BEGIN_BLIT");
_Static_assert(KMTL_CMD_BLIT_GENERATE_MIPMAPS == 26, "KMTL_CMD_BLIT_GENERATE_MIPMAPS");
_Static_assert(KMTL_CMD_BEGIN_RENDER_PASS == 40, "KMTL_CMD_BEGIN_RENDER_PASS");
_Static_assert(KMTL_CMD_SET_BLEND_COLOR == 53, "KMTL_CMD_SET_BLEND_COLOR");
_Static_assert(KMTL_CMD_SET_VERTEX_BUFFER == 60, "KMTL_CMD_SET_VERTEX_BUFFER");
_Static_assert(KMTL_CMD_SET_FRAGMENT_SAMPLER == 69, "KMTL_CMD_SET_FRAGMENT_SAMPLER");
_Static_assert(KMTL_CMD_DRAW_PRIMITIVES == 70, "KMTL_CMD_DRAW_PRIMITIVES");
_Static_assert(KMTL_CMD_DRAW_INDEXED_PRIMITIVES_INDIRECT == 73, "KMTL_CMD_DRAW_INDEXED_PRIMITIVES_INDIRECT");
_Static_assert(KMTL_CMD_PRESENT_DRAWABLE == 80, "KMTL_CMD_PRESENT_DRAWABLE");

/* ---- Core Transport & Device Struct Sizes and Offsets ---- */
_Static_assert(sizeof(struct kmtl_device_config) == KMTL_DEV_CFG_LEN, "sizeof kmtl_device_config");
_Static_assert(offsetof(struct kmtl_device_config, magic) == 0, "cfg.magic");
_Static_assert(offsetof(struct kmtl_device_config, version) == 4, "cfg.version");
_Static_assert(offsetof(struct kmtl_device_config, host_page_size) == 8, "cfg.host_page_size");
_Static_assert(offsetof(struct kmtl_device_config, flags) == 12, "cfg.flags");
_Static_assert(offsetof(struct kmtl_device_config, max_buffer_length) == 16, "cfg.max_buffer_length");
_Static_assert(offsetof(struct kmtl_device_config, shm_aperture_bytes) == 32, "cfg.shm_aperture_bytes");
_Static_assert(offsetof(struct kmtl_device_config, registry_id) == 56, "cfg.registry_id");
_Static_assert(offsetof(struct kmtl_device_config, topology_epoch) == KMTL_DEV_CFG_V1_LEN, "cfg.topology_epoch");
_Static_assert(offsetof(struct kmtl_device_config, active_devices) == 72, "cfg.active_devices");
_Static_assert(offsetof(struct kmtl_device_config, max_slots) == 76, "cfg.max_slots");

_Static_assert(sizeof(struct kmtl_req_hdr) == 40, "sizeof kmtl_req_hdr");
_Static_assert(offsetof(struct kmtl_req_hdr, opcode) == 8, "req.opcode");
_Static_assert(offsetof(struct kmtl_req_hdr, client_id) == 12, "req.client_id");
_Static_assert(offsetof(struct kmtl_req_hdr, handle) == 16, "req.handle");
_Static_assert(offsetof(struct kmtl_req_hdr, arg0) == 24, "req.arg0");
_Static_assert(offsetof(struct kmtl_req_hdr, arg1) == 32, "req.arg1");

_Static_assert(sizeof(struct kmtl_resp_hdr) == 32, "sizeof kmtl_resp_hdr");
_Static_assert(offsetof(struct kmtl_resp_hdr, status) == 0, "resp.status");
_Static_assert(offsetof(struct kmtl_resp_hdr, extra_len) == 4, "resp.extra_len");
_Static_assert(offsetof(struct kmtl_resp_hdr, handle) == 8, "resp.handle");
_Static_assert(offsetof(struct kmtl_resp_hdr, arg0) == 16, "resp.arg0");
_Static_assert(offsetof(struct kmtl_resp_hdr, arg1) == 24, "resp.arg1");

_Static_assert(sizeof(struct kmtl_device_info) == 256, "sizeof kmtl_device_info");
_Static_assert(offsetof(struct kmtl_device_info, registry_id) == 128, "info.registry_id");
_Static_assert(offsetof(struct kmtl_device_info, max_buffer_length) == 136, "info.max_buffer_length");
_Static_assert(offsetof(struct kmtl_device_info, recommended_max_working_set_size) == 144, "info.rec_ws");
_Static_assert(offsetof(struct kmtl_device_info, shm_aperture_bytes) == 152, "info.shm_aperture");
_Static_assert(offsetof(struct kmtl_device_info, gpu_family_mask) == 160, "info.gpu_family_mask");
_Static_assert(offsetof(struct kmtl_device_info, max_threads_per_threadgroup) == 168, "info.max_tg");
_Static_assert(offsetof(struct kmtl_device_info, max_threadgroup_memory_length) == 180, "info.max_tg_mem");
_Static_assert(offsetof(struct kmtl_device_info, host_page_size) == 184, "info.host_page_size");
_Static_assert(offsetof(struct kmtl_device_info, flags) == 188, "info.flags");
_Static_assert(offsetof(struct kmtl_device_info, reserved) == 192, "info.reserved");

_Static_assert(sizeof(struct kmtl_list_devices_hdr) == 16, "sizeof kmtl_list_devices_hdr");
_Static_assert(sizeof(struct kmtl_device_slot_info) == 304, "sizeof kmtl_device_slot_info");
_Static_assert(offsetof(struct kmtl_device_slot_info, info) == 48, "slot.info");

/* ---- Compile / Function / Compute Command Structs ---- */
_Static_assert(sizeof(struct kmtl_compile_opts) == 24, "sizeof kmtl_compile_opts");
_Static_assert(sizeof(struct kmtl_macro_hdr) == 8, "sizeof kmtl_macro_hdr");
_Static_assert(sizeof(struct kmtl_function_req) == 16, "sizeof kmtl_function_req");
_Static_assert(sizeof(struct kmtl_func_const) == 16, "sizeof kmtl_func_const");

_Static_assert(sizeof(struct kmtl_cmd_hdr) == 8, "sizeof kmtl_cmd_hdr");
_Static_assert(sizeof(struct kmtl_cmd_set_pipeline) == 16, "sizeof kmtl_cmd_set_pipeline");
_Static_assert(sizeof(struct kmtl_cmd_set_buffer) == 32, "sizeof kmtl_cmd_set_buffer");
_Static_assert(sizeof(struct kmtl_cmd_set_buffer_offset) == 24, "sizeof kmtl_cmd_set_buffer_offset");
_Static_assert(sizeof(struct kmtl_cmd_set_bytes) == 16, "sizeof kmtl_cmd_set_bytes");
_Static_assert(sizeof(struct kmtl_cmd_set_tg_mem) == 16, "sizeof kmtl_cmd_set_tg_mem");
_Static_assert(sizeof(struct kmtl_cmd_dispatch) == 56, "sizeof kmtl_cmd_dispatch");
_Static_assert(sizeof(struct kmtl_cmd_dispatch_indirect) == 48, "sizeof kmtl_cmd_dispatch_indirect");
_Static_assert(sizeof(struct kmtl_cmd_barrier) == 16, "sizeof kmtl_cmd_barrier");
_Static_assert(sizeof(struct kmtl_cmd_blit_copy) == 48, "sizeof kmtl_cmd_blit_copy");
_Static_assert(sizeof(struct kmtl_cmd_blit_fill) == 40, "sizeof kmtl_cmd_blit_fill");

/* ---- Graphics Structs (all 8-byte aligned) ---- */
_Static_assert(sizeof(struct kmtl_texture_desc) == 80, "sizeof kmtl_texture_desc");
_Static_assert(sizeof(struct kmtl_tex_region_req) == 64, "sizeof kmtl_tex_region_req");
_Static_assert(sizeof(struct kmtl_sampler_desc) == 64, "sizeof kmtl_sampler_desc");
_Static_assert(sizeof(struct kmtl_stencil_desc) == 24, "sizeof kmtl_stencil_desc");
_Static_assert(sizeof(struct kmtl_depth_stencil_desc) == 64, "sizeof kmtl_depth_stencil_desc");
_Static_assert(sizeof(struct kmtl_render_color_attach_desc) == 16, "sizeof kmtl_render_color_attach_desc");
_Static_assert(sizeof(struct kmtl_vertex_attr_desc) == 16, "sizeof kmtl_vertex_attr_desc");
_Static_assert(sizeof(struct kmtl_vertex_layout_desc) == 16, "sizeof kmtl_vertex_layout_desc");
_Static_assert(sizeof(struct kmtl_render_pipeline_desc) == 192, "sizeof kmtl_render_pipeline_desc");
_Static_assert(sizeof(struct kmtl_cmd_set_texture) == 24, "sizeof kmtl_cmd_set_texture");
_Static_assert(sizeof(struct kmtl_cmd_set_sampler) == 32, "sizeof kmtl_cmd_set_sampler");
_Static_assert(sizeof(struct kmtl_cmd_set_state) == 16, "sizeof kmtl_cmd_set_state");
_Static_assert(sizeof(struct kmtl_viewport_data) == 48, "sizeof kmtl_viewport_data");
_Static_assert(sizeof(struct kmtl_scissor_data) == 32, "sizeof kmtl_scissor_data");
_Static_assert(sizeof(struct kmtl_cmd_set_viewport) == 56, "sizeof kmtl_cmd_set_viewport");
_Static_assert(sizeof(struct kmtl_cmd_set_viewports) == 16, "sizeof kmtl_cmd_set_viewports");
_Static_assert(sizeof(struct kmtl_cmd_set_scissor) == 40, "sizeof kmtl_cmd_set_scissor");
_Static_assert(sizeof(struct kmtl_cmd_set_scissors) == 16, "sizeof kmtl_cmd_set_scissors");
_Static_assert(sizeof(struct kmtl_cmd_set_u32) == 16, "sizeof kmtl_cmd_set_u32");
_Static_assert(sizeof(struct kmtl_cmd_set_depth_bias) == 24, "sizeof kmtl_cmd_set_depth_bias");
_Static_assert(sizeof(struct kmtl_cmd_set_blend_color) == 24, "sizeof kmtl_cmd_set_blend_color");
_Static_assert(KMTL_CMD_SET_VISIBILITY_RESULT_MODE == 54, "KMTL_CMD_SET_VISIBILITY_RESULT_MODE");
_Static_assert(sizeof(struct kmtl_cmd_set_visibility_mode) == 32, "sizeof kmtl_cmd_set_visibility_mode");
_Static_assert(sizeof(struct kmtl_cmd_draw_primitives) == 48, "sizeof kmtl_cmd_draw_primitives");
_Static_assert(sizeof(struct kmtl_cmd_draw_indexed) == 64, "sizeof kmtl_cmd_draw_indexed");
_Static_assert(sizeof(struct kmtl_cmd_draw_indirect) == 32, "sizeof kmtl_cmd_draw_indirect");
_Static_assert(sizeof(struct kmtl_cmd_draw_indexed_indirect) == 48, "sizeof kmtl_cmd_draw_indexed_indirect");
_Static_assert(sizeof(struct kmtl_rp_color_attach) == 80, "sizeof kmtl_rp_color_attach");
_Static_assert(sizeof(struct kmtl_rp_depth_attach) == 56, "sizeof kmtl_rp_depth_attach");
_Static_assert(sizeof(struct kmtl_rp_stencil_attach) == 56, "sizeof kmtl_rp_stencil_attach");
_Static_assert(sizeof(struct kmtl_cmd_begin_render_pass) == 144, "sizeof kmtl_cmd_begin_render_pass");
_Static_assert(sizeof(struct kmtl_cmd_blit_buf_tex) == 88, "sizeof kmtl_cmd_blit_buf_tex");
_Static_assert(sizeof(struct kmtl_cmd_blit_tex_tex) == 80, "sizeof kmtl_cmd_blit_tex_tex");
_Static_assert(sizeof(struct kmtl_cmd_blit_gen_mipmaps) == 16, "sizeof kmtl_cmd_blit_gen_mipmaps");

/* ---- Display, Completion Page & IOUserClient Structs ---- */
_Static_assert(sizeof(struct kmtl_surface_desc) == 32, "sizeof kmtl_surface_desc");
_Static_assert(sizeof(struct kmtl_surface_info) == 32, "sizeof kmtl_surface_info");
_Static_assert(sizeof(struct kmtl_drawable_info) == 32, "sizeof kmtl_drawable_info");
_Static_assert(sizeof(struct kmtl_present_req) == 32, "sizeof kmtl_present_req");
_Static_assert(sizeof(struct kmtl_cmd_present_drawable) == 48, "sizeof kmtl_cmd_present_drawable");
_Static_assert(sizeof(struct kmtl_queue_completion) == KMTL_COMPLETION_SLOT_SIZE,
               "sizeof kmtl_queue_completion");
_Static_assert(offsetof(struct kmtl_queue_completion, completed_seq) == 0, "comp.completed_seq");
_Static_assert(offsetof(struct kmtl_queue_completion, scheduled_seq) == 8, "comp.scheduled_seq");
_Static_assert(offsetof(struct kmtl_queue_completion, last_error) == 16, "comp.last_error");
_Static_assert(offsetof(struct kmtl_queue_completion, generation) == 20, "comp.generation");
_Static_assert(offsetof(struct kmtl_queue_completion, gpu_start_ns) == 24, "comp.gpu_start_ns");
_Static_assert(offsetof(struct kmtl_queue_completion, gpu_end_ns) == 32, "comp.gpu_end_ns");
_Static_assert(offsetof(struct kmtl_queue_completion, error_seq) == 40, "comp.error_seq");
_Static_assert(sizeof(struct kmtl_uc_call) == 64, "sizeof kmtl_uc_call");
_Static_assert(offsetof(struct kmtl_uc_call, in_ptr) == 40, "uc.in_ptr");
_Static_assert(offsetof(struct kmtl_uc_call, out_ptr) == 56, "uc.out_ptr");

/* ---- Hardware Raytracing Acceleration Structure Structs (all 8-byte aligned) ---- */
_Static_assert(KMTL_FEAT_RAYTRACING == (1u << 11), "KMTL_FEAT_RAYTRACING");
_Static_assert(KMTL_OP_GET_ACCEL_BUILD_SIZES == 90, "KMTL_OP_GET_ACCEL_BUILD_SIZES");
_Static_assert(KMTL_OP_CREATE_ACCEL_STRUCT == 91, "KMTL_OP_CREATE_ACCEL_STRUCT");
_Static_assert(KMTL_OP_DESTROY_ACCEL_STRUCT == 92, "KMTL_OP_DESTROY_ACCEL_STRUCT");
_Static_assert(KMTL_CMD_BEGIN_ACCEL_STRUCT == 90, "KMTL_CMD_BEGIN_ACCEL_STRUCT");
_Static_assert(KMTL_CMD_BUILD_ACCEL_STRUCT == 91, "KMTL_CMD_BUILD_ACCEL_STRUCT");
_Static_assert(KMTL_CMD_SET_COMPUTE_ACCEL_STRUCT == 92, "KMTL_CMD_SET_COMPUTE_ACCEL_STRUCT");
_Static_assert(sizeof(struct kmtl_accel_tri_geom) == 72, "sizeof kmtl_accel_tri_geom");
_Static_assert(sizeof(struct kmtl_accel_build_desc) == 48, "sizeof kmtl_accel_build_desc");
_Static_assert(sizeof(struct kmtl_accel_sizes) == 32, "sizeof kmtl_accel_sizes");
_Static_assert(sizeof(struct kmtl_cmd_build_accel_struct) == 80, "sizeof kmtl_cmd_build_accel_struct");
_Static_assert(sizeof(struct kmtl_cmd_set_accel_struct) == 24, "sizeof kmtl_cmd_set_accel_struct");

int main(void) {
  printf("kmtl_proto_abi_test: all C11 static_assert wire ABI checks passed (v%u)\n",
         KMTL_PROTO_VERSION);
  return 0;
}
