// Copyright 2026 deacondesperado
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum layers {
    _BASE,
    _FN,
    _RA,
    _SET,
    _FOL,
    _CAT,
};

enum unicode_names {
    // Greek letters (relational algebra)
    U_SIGMA,
    U_PI,
    U_RHO,
    U_GAMMA,
    U_TAU,
    U_DELTA,

    // Relational operators
    U_BOWTIE,
    U_LJOIN,
    U_RJOIN,
    U_FJOIN,
    U_CROSS,
    U_DIVOP,
    U_ASSIGN,

    // Set operators
    U_UNION,
    U_ISECT,
    U_SDIFF,
    U_SETMNS,
    U_SYMDIF,

    // Set membership and relations
    U_ELEM,
    U_NELEM,
    U_EMPTY,
    U_PWRSET,
    U_PSUB,
    U_PSUP,
    U_NSUB,
    U_NSUP,
    U_SUBSE,
    U_SUPSE,
    U_ALEPH,

    // First-order predicate logic
    U_FORALL,
    U_EXISTS,
    U_NEXIST,
    U_LNOT,
    U_LAND,
    U_LOR,
    U_IMPL,
    U_BICOND,
    U_EQUIV,
    U_NEQUIV,
    U_PROVES,
    U_MODELS,
    U_TOP,
    U_BOTTOM,
    U_THEREF,
    U_BECAUSE,

    // Category theory
    U_COMP,
    U_MAPSTO,
    U_EPI,
    U_MONO,
    U_ISOM,
    U_CATEQ,
    U_ADJNT,
    U_NATTR,
    U_PROD,
    U_COPROD,
    U_TENSOR,
    U_DSUM,
    U_ETA,
    U_EPSLN,
    U_LANGLE,
    U_RANGLE,
};

const uint32_t unicode_map[] PROGMEM = {
    // Greek letters
    [U_SIGMA]   = 0x03C3, // σ  selection
    [U_PI]      = 0x03C0, // π  projection
    [U_RHO]     = 0x03C1, // ρ  rename
    [U_GAMMA]   = 0x03B3, // γ  aggregation
    [U_TAU]     = 0x03C4, // τ  sort
    [U_DELTA]   = 0x03B4, // δ  duplicate elimination

    // Relational operators
    [U_BOWTIE]  = 0x22C8, // ⋈  natural join
    [U_LJOIN]   = 0x27D5, // ⟕  left outer join
    [U_RJOIN]   = 0x27D6, // ⟖  right outer join
    [U_FJOIN]   = 0x27D7, // ⟗  full outer join
    [U_CROSS]   = 0x00D7, // ×  cross product
    [U_DIVOP]   = 0x00F7, // ÷  division
    [U_ASSIGN]  = 0x2190, // ←  assignment

    // Set operators
    [U_UNION]   = 0x222A, // ∪
    [U_ISECT]   = 0x2229, // ∩
    [U_SDIFF]   = 0x2212, // −  set difference
    [U_SETMNS]  = 0x2216, // ∖  set minus
    [U_SYMDIF]  = 0x25B3, // △  symmetric difference

    // Set membership and relations
    [U_ELEM]    = 0x2208, // ∈  element of
    [U_NELEM]   = 0x2209, // ∉  not element of
    [U_EMPTY]   = 0x2205, // ∅  empty set
    [U_PWRSET]  = 0x2118, // ℘  power set
    [U_PSUB]    = 0x2282, // ⊂  proper subset
    [U_PSUP]    = 0x2283, // ⊃  proper superset
    [U_NSUB]    = 0x2284, // ⊄  not subset
    [U_NSUP]    = 0x2285, // ⊅  not superset
    [U_SUBSE]   = 0x2286, // ⊆  subset or equal
    [U_SUPSE]   = 0x2287, // ⊇  superset or equal
    [U_ALEPH]   = 0x2135, // ℵ  aleph

    // First-order predicate logic
    [U_FORALL]  = 0x2200, // ∀  for all
    [U_EXISTS]  = 0x2203, // ∃  there exists
    [U_NEXIST]  = 0x2204, // ∄  does not exist
    [U_LNOT]    = 0x00AC, // ¬  negation
    [U_LAND]    = 0x2227, // ∧  logical and
    [U_LOR]     = 0x2228, // ∨  logical or
    [U_IMPL]    = 0x2192, // →  implies
    [U_BICOND]  = 0x2194, // ↔  biconditional
    [U_EQUIV]   = 0x2261, // ≡  logical equivalence
    [U_NEQUIV]  = 0x2262, // ≢  not equivalent
    [U_PROVES]  = 0x22A2, // ⊢  proves / turnstile
    [U_MODELS]  = 0x22A8, // ⊨  models / entails
    [U_TOP]     = 0x22A4, // ⊤  tautology
    [U_BOTTOM]  = 0x22A5, // ⊥  contradiction
    [U_THEREF]  = 0x2234, // ∴  therefore
    [U_BECAUSE] = 0x2235, // ∵  because

    // Category theory
    [U_COMP]    = 0x2218, // ∘  composition
    [U_MAPSTO]  = 0x21A6, // ↦  maps to
    [U_EPI]     = 0x21A0, // ↠  epimorphism
    [U_MONO]    = 0x21A3, // ↣  monomorphism
    [U_ISOM]    = 0x2245, // ≅  isomorphism
    [U_CATEQ]   = 0x2243, // ≃  categorical equivalence
    [U_ADJNT]   = 0x22A3, // ⊣  adjunction
    [U_NATTR]   = 0x21D2, // ⇒  natural transformation
    [U_PROD]    = 0x220F, // ∏  product
    [U_COPROD]  = 0x2210, // ∐  coproduct
    [U_TENSOR]  = 0x2297, // ⊗  tensor product
    [U_DSUM]    = 0x2295, // ⊕  direct sum / biproduct
    [U_ETA]     = 0x03B7, // η  unit of adjunction
    [U_EPSLN]   = 0x03B5, // ε  counit of adjunction
    [U_LANGLE]  = 0x27E8, // ⟨  left angle bracket
    [U_RANGLE]  = 0x27E9, // ⟩  right angle bracket
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    /*
     * Base Layer
     *
     * Top row selects math layers via TO(). Tall Enter doubles as
     * FN hold via LT().
     *
     * ┌──────┬──────┬──────┬──────┐
     * │  RA  │ SET  │ FOL  │ CAT  │
     * ├──────┼──────┼──────┼──────┤
     * │ Num  │  /   │  *   │  -   │
     * ├──────┼──────┼──────┼──────┤
     * │  7   │  8   │  9   │      │
     * ├──────┼──────┼──────┤  +   │
     * │  4   │  5   │  6   │      │
     * ├──────┼──────┼──────┼──────┤
     * │  1   │  2   │  3   │      │
     * ├──────┴──────┼──────┤Enter │
     * │  0          │  .   │/ FN  │
     * └─────────────┴──────┴──────┘
     */
    [_BASE] = LAYOUT_numpad_6x4(
        TO(_RA),  TO(_SET), TO(_FOL),  TO(_CAT),
        KC_NUM,   KC_PSLS,  KC_PAST,   KC_PMNS,
        KC_P7,    KC_P8,    KC_P9,
        KC_P4,    KC_P5,    KC_P6,     KC_PPLS,
        KC_P1,    KC_P2,    KC_P3,
        KC_P0,              KC_PDOT,   LT(_FN, KC_PENT)
    ),

    /*
     * Function Layer (hold tall Enter on base)
     *
     * ┌──────┬──────┬──────┬──────┐
     * │ Esc  │ Bksp │ Tab  │ Boot │
     * ├──────┼──────┼──────┼──────┤
     * │RGBNx │RGB V+│RGB H+│ Del  │
     * ├──────┼──────┼──────┼──────┤
     * │RGBPv │RGB V-│RGB H-│      │
     * ├──────┼──────┼──────┤      │
     * │RGB S+│RGB D+│ Prev │      │
     * ├──────┼──────┼──────┼──────┤
     * │RGB S-│RGB D-│ Play │      │
     * ├──────┴──────┼──────┤      │
     * │ RGB Toggle  │ Next │      │
     * └─────────────┴──────┴──────┘
     */
    [_FN] = LAYOUT_numpad_6x4(
        KC_ESC,   KC_BSPC,  KC_TAB,    QK_BOOT,
        RM_NEXT,  RM_VALU,  RM_HUEU,   KC_DEL,
        RM_PREV,  RM_VALD,  RM_HUED,
        RM_SATU,  RM_SPDU,  KC_MPRV,   _______,
        RM_SATD,  RM_SPDD,  KC_MPLY,
        RM_TOGG,            KC_MNXT,   _______
    ),

    /*
     * Relational Algebra
     *
     * ┌──────┬──────┬──────┬──────┐
     * │  RA  │ SET  │ FOL  │ CAT  │
     * ├──────┼──────┼──────┼──────┤
     * │  σ   │  π   │  ρ   │  ×   │  select, project, rename, cross
     * ├──────┼──────┼──────┼──────┤
     * │  ⋈   │  ⟕   │  ⟖   │      │
     * ├──────┼──────┼──────┤  ⟗   │  joins: natural, left, right, full
     * │  ∪   │  ∩   │  −   │      │  union, intersect, difference
     * ├──────┼──────┼──────┼──────┤
     * │  γ   │  τ   │  δ   │      │
     * ├──────┴──────┼──────┤  ←   │  aggregate, sort, dedup, assignment
     * │  ← BASE     │  ÷   │      │  division
     * └─────────────┴──────┴──────┘
     */
    [_RA] = LAYOUT_numpad_6x4(
        TO(_RA),      TO(_SET),    TO(_FOL),    TO(_CAT),
        UM(U_SIGMA),  UM(U_PI),    UM(U_RHO),   UM(U_CROSS),
        UM(U_BOWTIE), UM(U_LJOIN), UM(U_RJOIN),
        UM(U_UNION),  UM(U_ISECT), UM(U_SDIFF), UM(U_FJOIN),
        UM(U_GAMMA),  UM(U_TAU),   UM(U_DELTA),
        TO(_BASE),                 UM(U_DIVOP), UM(U_ASSIGN)
    ),

    /*
     * Set Theory
     *
     * ┌──────┬──────┬──────┬──────┐
     * │  RA  │ SET  │ FOL  │ CAT  │
     * ├──────┼──────┼──────┼──────┤
     * │  ∈   │  ∉   │  ∅   │  ℘   │  member, not member, empty, power set
     * ├──────┼──────┼──────┼──────┤
     * │  ⊂   │  ⊃   │  ⊄   │      │
     * ├──────┼──────┼──────┤  ∪   │  subset/superset family
     * │  ⊆   │  ⊇   │  ⊅   │      │
     * ├──────┼──────┼──────┼──────┤
     * │  ∩   │  ∖   │  △   │      │
     * ├──────┴──────┼──────┤  ×   │  intersect, set minus, sym diff, cartesian
     * │  ← BASE     │  ℵ   │      │  aleph
     * └─────────────┴──────┴──────┘
     */
    [_SET] = LAYOUT_numpad_6x4(
        TO(_RA),      TO(_SET),    TO(_FOL),    TO(_CAT),
        UM(U_ELEM),   UM(U_NELEM), UM(U_EMPTY), UM(U_PWRSET),
        UM(U_PSUB),   UM(U_PSUP),  UM(U_NSUB),
        UM(U_SUBSE),  UM(U_SUPSE), UM(U_NSUP),  UM(U_UNION),
        UM(U_ISECT),  UM(U_SETMNS),UM(U_SYMDIF),
        TO(_BASE),                 UM(U_ALEPH), UM(U_CROSS)
    ),

    /*
     * First-Order Predicate Logic
     *
     * ┌──────┬──────┬──────┬──────┐
     * │  RA  │ SET  │ FOL  │ CAT  │
     * ├──────┼──────┼──────┼──────┤
     * │  ∀   │  ∃   │  ∄   │  ¬   │  for all, exists, not exists, negation
     * ├──────┼──────┼──────┼──────┤
     * │  ∧   │  ∨   │  →   │      │
     * ├──────┼──────┼──────┤  ⊢   │  and, or, implies, proves
     * │  ↔   │  ≡   │  ≢   │      │  biconditional, equivalence, not equiv
     * ├──────┼──────┼──────┼──────┤
     * │  ⊤   │  ⊥   │  ∴   │      │
     * ├──────┴──────┼──────┤  ⊨   │  top, bottom, therefore, models
     * │  ← BASE     │  ∵   │      │  because
     * └─────────────┴──────┴──────┘
     */
    [_FOL] = LAYOUT_numpad_6x4(
        TO(_RA),       TO(_SET),     TO(_FOL),     TO(_CAT),
        UM(U_FORALL),  UM(U_EXISTS), UM(U_NEXIST), UM(U_LNOT),
        UM(U_LAND),    UM(U_LOR),    UM(U_IMPL),
        UM(U_BICOND),  UM(U_EQUIV),  UM(U_NEQUIV), UM(U_PROVES),
        UM(U_TOP),     UM(U_BOTTOM), UM(U_THEREF),
        TO(_BASE),                   UM(U_BECAUSE),UM(U_MODELS)
    ),

    /*
     * Category Theory
     *
     * ┌──────┬──────┬──────┬──────┐
     * │  RA  │ SET  │ FOL  │ CAT  │
     * ├──────┼──────┼──────┼──────┤
     * │  ∘   │  ↦   │  ↠   │  ↣   │  compose, maps to, epi, mono
     * ├──────┼──────┼──────┼──────┤
     * │  ≅   │  ≃   │  ⊣   │      │
     * ├──────┼──────┼──────┤  ⇒   │  isom, equiv, adjunction, nat trans
     * │  ∏   │  ∐   │  ⊗   │      │  product, coproduct, tensor
     * ├──────┼──────┼──────┼──────┤
     * │  η   │  ε   │  ⟨   │      │
     * ├──────┴──────┼──────┤  ⊕   │  unit, counit, angle brackets, direct sum
     * │  ← BASE     │  ⟩   │      │
     * └─────────────┴──────┴──────┘
     */
    [_CAT] = LAYOUT_numpad_6x4(
        TO(_RA),       TO(_SET),     TO(_FOL),     TO(_CAT),
        UM(U_COMP),    UM(U_MAPSTO), UM(U_EPI),    UM(U_MONO),
        UM(U_ISOM),    UM(U_CATEQ),  UM(U_ADJNT),
        UM(U_PROD),    UM(U_COPROD), UM(U_TENSOR), UM(U_NATTR),
        UM(U_ETA),     UM(U_EPSLN),  UM(U_LANGLE),
        TO(_BASE),                   UM(U_RANGLE), UM(U_DSUM)
    ),
};
// clang-format on

// LED index map (from keyboard.json rgb_matrix.layout):
//   0=[0,0]  1=[0,1]  2=[0,2]  3=[0,3]     nav row
//   4=[1,0]  5=[1,1]  6=[1,2]  7=[1,3]
//   8=[2,0]  9=[2,1] 10=[2,2]
//  11=[3,0] 12=[3,1] 13=[3,2] 14=[2,3]     14 = tall +
//  15=[4,0] 16=[4,1] 17=[4,2]
//  18=[5,0] 19=[5,2] 20=[4,3]              18 = wide 0, 20 = tall Enter

#define HOME_LED 18

static const uint8_t PROGMEM layer_colors[][3] = {
    [_RA]  = {20,  50,  200}, // blue — relational algebra
    [_SET] = {20,  180, 50},  // green — set theory
    [_FOL] = {220, 160, 10},  // amber — predicate logic
    [_CAT] = {160, 30,  200}, // purple — category theory
};

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state);

    // Base/FN: solid ice blue
    if (layer < _RA) {
        for (uint8_t i = led_min; i < led_max; i++) {
            rgb_matrix_set_color(i, 180, 220, 255);
        }
        return false;
    }

    uint8_t bg_r = pgm_read_byte(&layer_colors[layer][0]);
    uint8_t bg_g = pgm_read_byte(&layer_colors[layer][1]);
    uint8_t bg_b = pgm_read_byte(&layer_colors[layer][2]);

    for (uint8_t i = led_min; i < led_max; i++) {
        rgb_matrix_set_color(i, bg_r, bg_g, bg_b);
    }

    // Active layer's nav key: bright white
    uint8_t active_nav = layer - _RA;
    if (active_nav >= led_min && active_nav < led_max) {
        rgb_matrix_set_color(active_nav, 255, 255, 255);
    }

    // Other nav keys: dim tint of their own layer color
    for (uint8_t i = 0; i < 4; i++) {
        if (i != active_nav && i >= led_min && i < led_max) {
            uint8_t li = _RA + i;
            rgb_matrix_set_color(i,
                pgm_read_byte(&layer_colors[li][0]) / 4,
                pgm_read_byte(&layer_colors[li][1]) / 4,
                pgm_read_byte(&layer_colors[li][2]) / 4);
        }
    }

    // Home key: soft white
    if (HOME_LED >= led_min && HOME_LED < led_max) {
        rgb_matrix_set_color(HOME_LED, 140, 140, 140);
    }

    return true;
}
