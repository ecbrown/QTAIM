#!/usr/bin/env Rscript
# Reproduce the two analytic electrostatics figures for the punctured-Green tutorial.
# Run from any directory with: Rscript make_punctured_plots.R

suppressPackageStartupMessages({
  library(ggplot2)
  library(gridExtra)
  library(ragg)
})

script_arg <- grep("^--file=", commandArgs(trailingOnly = FALSE), value = TRUE)
script_path <- normalizePath(sub("^--file=", "", script_arg[[1L]]), mustWork = TRUE)
out_dir <- dirname(script_path)

theme_science <- theme_minimal(base_size = 13) +
  theme(
    plot.title = element_text(face = "bold", size = 15, margin = margin(b = 5)),
    plot.subtitle = element_text(size = 11, color = "#333333", margin = margin(b = 8)),
    plot.caption = element_text(size = 9, color = "#333333", hjust = 0, margin = margin(t = 7)),
    axis.title = element_text(face = "bold"),
    panel.grid.minor = element_blank(),
    legend.position = "top",
    legend.title = element_blank()
  )
pow10_labels <- function(x) parse(text = paste0("10^{", round(log10(x)), "}"))
wrap_caption <- function(x, width = 118L) paste(strwrap(x, width = width), collapse = "\n")

# 1. Near a point nucleus, compare the self-field shell energy with a bounded
# regular field. Gaussian atomic units: U = (8 pi)^-1 int |E|^2 dV.
Z <- 1
E0 <- 0.2 # locally uniform regular field, in Ha/(|e| a0)
r <- 10^seq(-4, log10(0.2), length.out = 500)
shell <- data.frame(
  r = rep(r, 3L),
  value = c(Z^2 / (2 * r^2), rep(Z * E0 / 2, length(r)), rep(Z * E0, length(r))),
  curve = factor(
    rep(c("bare point self field", "smooth cross field: exact absolute shell", "smooth cross field: sup bound"),
        each = length(r)),
    levels = c("bare point self field", "smooth cross field: exact absolute shell", "smooth cross field: sup bound")
  )
)

p1 <- ggplot(shell, aes(x = r, y = value, color = curve, linetype = curve)) +
  geom_line(linewidth = 1.05) +
  scale_x_log10(breaks = 10^seq(-4, -1, by = 1), labels = pow10_labels) +
  scale_y_log10(breaks = 10^seq(-1, 7, by = 2), labels = pow10_labels) +
  scale_color_manual(values = c("#B2182B", "#2166AC", "#67A9CF")) +
  scale_linetype_manual(values = c("solid", "solid", "22")) +
  labs(
    title = "A point self field diverges; a smooth cross field does not",
    subtitle = "Z = 1; locally uniform regular field E₀ = 0.2 Ha/(|e| a₀)",
    x = expression("radius from point source, " * r ~ (a[0])),
    y = expression("radial shell energy " * d * U / d * r ~ ("Ha" / a[0])),
    caption = wrap_caption(paste0(
      "Shell convention: dU/dr = (r^2/8π)∫|E|²dΩ; cross uses (r²/4π)∫E_point·E_reg dΩ. ",
      "For constant E₀, the signed full-shell cross term is zero because ∫cosθ dΩ = 0. ",
      "The plotted positive cross curves are its exact absolute angular integral ZE₀/2 and the looser sup bound ZE₀."
    ))
  ) + theme_science

ggsave(
  filename = file.path(out_dir, "01-point-self-vs-finite-cross.png"),
  plot = p1, device = ragg::agg_png, width = 10, height = 6.5, units = "in", res = 240, bg = "white"
)

# 2. Exact point charge +Z and normalized uniform negative cloud -Q inside a.
# Punctured-Maxwell potential density excludes the nuclear self square:
#   (8 pi)^-1 [2 E_nuc.E_e + |E_e|^2].
# The radial shell integrand and the two omitted-volume terms are integrated
# numerically below and checked against separately derived closed forms.
Z <- 1
Q <- 1
a <- 1
epsilon <- 0.02
R <- seq(1.05, 12, length.out = 72)

v_cross_in <- function(r) -Z * Q * r / a^3
v_cloud_in <- function(r) Q^2 * r^4 / (2 * a^6)
v_cross_out <- function(r) -Z * Q / r^2
v_cloud_out <- function(r) Q^2 / (2 * r^2)
v_in <- function(r) v_cross_in(r) + v_cloud_in(r)
v_out <- function(r) v_cross_out(r) + v_cloud_out(r)

quad <- function(f, lower, upper) {
  integrate(f, lower = lower, upper = upper, rel.tol = 1e-12, abs.tol = 1e-13,
            subdivisions = 1000L, stop.on.error = TRUE)$value
}

v_num <- vapply(R, function(outer) quad(v_in, epsilon, a) + quad(v_out, a, outer), numeric(1))
v_exact_cut <- function(outer) {
  -Z * Q / (2 * a) + Z * Q * epsilon^2 / (2 * a^3) + Q^2 / (10 * a) -
    Q^2 * epsilon^5 / (10 * a^6) + (-Z * Q + Q^2 / 2) * (1 / a - 1 / outer)
}
v_exact <- v_exact_cut(R)
v_small <- quad(v_in, 0, epsilon)
v_far <- vapply(R, function(outer) quad(v_out, outer, Inf), numeric(1))
v_limit <- -3 * Z * Q / (2 * a) + 3 * Q^2 / (5 * a)
v_corrected <- v_num + v_small + v_far

# Green-vector surface terms for S = phi_tot E_tot - phi_nuc E_nuc.
# These are surface fluxes, distinct from the omitted small-ball volume V_small above.
phi_e_inside <- function(r) -Q * (3 * a^2 - r^2) / (2 * a^3)
green_inner <- function(eps) {
  phi_e <- phi_e_inside(eps)
  0.5 * (-Z * Q * eps^2 / a^3 + Z * phi_e - Q * phi_e * eps^3 / a^3)
}
green_outer <- function(outer) (-Z * Q + Q^2 / 2) / outer
eps_grid <- 10^seq(-4, log10(0.2), length.out = 300)
outer_grid <- seq(1.05, 12, length.out = 300)
green_df <- rbind(
  data.frame(radius = eps_grid, flux = green_inner(eps_grid), term = "inner sphere flux (radius ε)"),
  data.frame(radius = outer_grid, flux = green_outer(outer_grid), term = "far sphere flux (radius R)")
)
green_df$term <- factor(green_df$term,
                        levels = c("inner sphere flux (radius ε)", "far sphere flux (radius R)"))

# Direct angular quadrature of the Green-vector flux checks the radial formula and orientation.
phi_nuc <- function(r) Z / r
field_nuc <- function(r) Z / r^2
field_e_inside <- function(r) -Q * r / a^3
green_radial_inside <- function(r) {
  phi_nuc(r) * field_e_inside(r) + phi_e_inside(r) * field_nuc(r) +
    phi_e_inside(r) * field_e_inside(r)
}
surface_quad_inner <- function(eps) {
  angular <- integrate(function(theta) green_radial_inside(eps) * eps^2 * sin(theta),
                       lower = 0, upper = pi, rel.tol = 1e-12, abs.tol = 1e-13)$value
  2 * pi * angular / (8 * pi)
}
phi_e_outside <- function(r) -Q / r
field_e_outside <- function(r) -Q / r^2
green_radial_outside <- function(r) {
  (phi_nuc(r) + phi_e_outside(r)) * (field_nuc(r) + field_e_outside(r)) -
    phi_nuc(r) * field_nuc(r)
}
surface_quad_outer <- function(outer) {
  angular <- integrate(function(theta) green_radial_outside(outer) * outer^2 * sin(theta),
                       lower = 0, upper = pi, rel.tol = 1e-12, abs.tol = 1e-13)$value
  2 * pi * angular / (8 * pi)
}
surface_radii <- c(1e-4, 0.02, 0.2, 0.5)
surface_checks <- c(
  inner_surface_quadrature_error_Ha = max(abs(vapply(surface_radii, surface_quad_inner, numeric(1)) -
                                                 green_inner(surface_radii))),
  outer_surface_quadrature_error_Ha = max(abs(vapply(c(1.1, 2, 5, 12), surface_quad_outer, numeric(1)) -
                                                 green_outer(c(1.1, 2, 5, 12)))),
  inner_limit_error_Ha = abs(green_inner(1e-5) - (-3 * Z * Q / (4 * a))),
  far_flux_tail_match_error_Ha = max(abs(v_far - green_outer(R)))
)

# Independent component checks: Coulomb cross term and cloud self energy.
cross_quad <- quad(v_cross_in, 0, a) + quad(v_cross_out, a, Inf)
cloud_self_quad <- quad(v_cloud_in, 0, a) + quad(v_cloud_out, a, Inf)
cross_exact <- -3 * Z * Q / (2 * a)
cloud_self_exact <- 3 * Q^2 / (5 * a)
checks <- c(
  cross_term_error_Ha = abs(cross_quad - cross_exact),
  cloud_self_error_Ha = abs(cloud_self_quad - cloud_self_exact),
  truncated_integral_error_Ha = max(abs(v_num - v_exact)),
  corrected_limit_error_Ha = max(abs(v_corrected - v_limit)),
  far_term_error_Ha = max(abs(v_far - (-Z * Q + Q^2 / 2) / R))
)
if (any(!is.finite(c(checks, surface_checks))) || max(c(checks, surface_checks)) > 2e-10) {
  stop("Closed-form / quadrature validation failed: ",
       paste(c(names(checks), names(surface_checks)), c(checks, surface_checks), collapse = "; "))
}

df_main <- data.frame(
  R = rep(R, 3L),
  energy = c(v_num, v_exact, v_corrected),
  series = factor(rep(c("punctured quadrature", "punctured closed form", "after inner + far corrections"), each = length(R)),
                  levels = c("punctured quadrature", "punctured closed form", "after inner + far corrections"))
)
p2a <- ggplot(df_main, aes(x = R, y = energy, color = series, linetype = series)) +
  geom_line(data = subset(df_main, series != "punctured quadrature"), linewidth = 1) +
  geom_point(data = subset(df_main, series == "punctured quadrature"), size = 1.35, alpha = 0.8) +
  geom_hline(yintercept = v_limit, color = "#222222", linetype = "dotted", linewidth = 0.8) +
  scale_color_manual(values = c("#2166AC", "#67A9CF", "#1B7837")) +
  scale_linetype_manual(values = c("solid", "dashed", "solid")) +
  labs(
    title = "Punctured Maxwell energy: a +1 point charge and normalized −1 cloud",
    subtitle = "Uniform negative cloud of radius a = 1 a₀; fixed puncture ε = 0.02 a₀",
    x = expression("outer integration radius, " * R ~ (a[0])),
    y = "regularized field-energy integral (Ha)",
    caption = wrap_caption(paste0(
      "The integrand is (8π)^−1[2 E_nuc·E_e + |E_e|²]; the divergent nuclear self square is excluded. ",
      "Add the omitted inner-volume term V_small = ", format(v_small, digits = 8),
      " Ha and far tail V_far = −1/(2R) Ha to obtain the full-space limit −0.9 Ha."
    ))
  ) + theme_science + theme(legend.position = "bottom")

df_terms <- data.frame(
  R = rep(R, 2L),
  magnitude = c(rep(abs(v_small), length(R)), abs(v_far)),
  term = factor(rep(c("inner puncture volume |V_small| (fixed ε)", "far-sphere tail |V_far|"), each = length(R)),
                levels = c("inner puncture volume |V_small| (fixed ε)", "far-sphere tail |V_far|"))
)
p2b <- ggplot(df_terms, aes(x = R, y = magnitude, color = term, linetype = term)) +
  geom_line(linewidth = 1) +
  scale_y_log10(labels = pow10_labels) +
  scale_color_manual(values = c("#762A83", "#D95F02")) +
  scale_linetype_manual(values = c("solid", "dashed")) +
  labs(
    title = "Magnitudes of the two omitted pieces",
    subtitle = paste0("Both signed corrections are negative here; V_small = ", format(v_small, digits = 8), " Ha."),
    x = expression("outer radius " * R ~ (a[0])),
    y = "absolute correction (Ha)"
  ) + theme_science + theme(legend.position = "bottom", plot.title = element_text(size = 12))

png(file.path(out_dir, "02-uniform-cloud-punctured-energy.png"), width = 2400, height = 2100, res = 240, bg = "white")
gridExtra::grid.arrange(p2a, p2b, ncol = 1, heights = c(2.25, 1.15))
grDevices::dev.off()

p3a <- ggplot(subset(green_df, term == "inner sphere flux (radius ε)"),
              aes(x = radius, y = flux)) +
  geom_line(color = "#762A83", linewidth = 1.1) +
  geom_hline(yintercept = -3 * Z * Q / (4 * a), color = "#222222", linetype = "dotted", linewidth = 0.8) +
  scale_x_log10(breaks = c(1e-4, 1e-3, 1e-2, 1e-1), labels = pow10_labels) +
  coord_cartesian(ylim = c(-0.756, -0.748)) +
  labs(
    title = "Inner puncture sphere",
    subtitle = "Raw flux uses +r̂; punctured-domain outward normal is −r̂",
    x = expression("puncture radius, " * epsilon ~ (a[0])),
    y = "Green-vector flux (Ha)",
    caption = expression(B[inner](epsilon) %->% (1/2) * Z * phi[e](0) == -3/4 ~ "Ha")
  ) + theme_science + theme(legend.position = "none", plot.title = element_text(size = 12))

p3b <- ggplot(subset(green_df, term == "far sphere flux (radius R)"), aes(x = radius, y = flux)) +
  geom_line(color = "#D95F02", linewidth = 1.1) +
  geom_hline(yintercept = 0, color = "#222222", linetype = "dotted", linewidth = 0.8) +
  coord_cartesian(ylim = c(-0.55, 0.05)) +
  labs(
    title = "Outer sphere",
    subtitle = wrap_caption("Neutral outside; self-field subtraction leaves flux −1/(2R).", width = 30L),
    x = expression("outer radius, " * R ~ (a[0])),
    y = "Green-vector flux (Ha)",
    caption = expression(B[outer](R) == -1/(2 * R) ~ "Ha" %->% 0)
  ) + theme_science + theme(legend.position = "none", plot.title = element_text(size = 12))

png(file.path(out_dir, "03-green-boundary-sphere-terms.png"), width = 2400, height = 1200, res = 240, bg = "white")
gridExtra::grid.arrange(p3a, p3b, ncol = 2)
grDevices::dev.off()

cat("Closed-form vs quadrature checks (Ha):\n")
for (nm in names(checks)) cat(sprintf("  %-31s %.3e\n", nm, checks[[nm]]))
for (nm in names(surface_checks)) cat(sprintf("  %-31s %.3e\n", nm, surface_checks[[nm]]))
cat(sprintf("Analytic cross term:   %.12f Ha\n", cross_exact))
cat(sprintf("Analytic cloud self:   %.12f Ha\n", cloud_self_exact))
cat(sprintf("Analytic total limit:  %.12f Ha\n", v_limit))
cat(sprintf("Inner omitted term:    %.12f Ha\n", v_small))
cat(sprintf("Far tail at R=2:       %.12f Ha\n", (-Z * Q + Q^2 / 2) / 2))
cat(sprintf("Inner Green flux ε→0:  %.12f Ha (radial normal +rhat)\n", -3 * Z * Q / (4 * a)))
cat("Wrote PNGs under ", out_dir, "\n", sep = "")
