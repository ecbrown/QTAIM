#!/usr/bin/env Rscript

# Reproducible teaching schematics for the punctured-basin Green's theorem page.
# Geometric illustrations only; not numerical results or molecular calculations.
# PNGs are written beside this script with Cairo and the installed Georgia font.

suppressPackageStartupMessages(library(ggplot2))
suppressPackageStartupMessages(library(grid))
if (!capabilities("cairo")) stop("R was built without Cairo PNG support")

out_dir <- dirname(normalizePath(sub("^--file=", "", grep("^--file=", commandArgs(), value = TRUE)[1])))
bg <- "#F7F5F0"
ink <- "#233244"
muted <- "#657487"
basin_a <- "#DCE8F1"
basin_b <- "#F0E7D7"
blue <- "#315F83"
orange <- "#B85F32"
teal <- "#287B7A"
red <- "#B5443C"

circle <- function(cx, cy, r, n = 361) {
  t <- seq(0, 2 * pi, length.out = n)
  data.frame(x = cx + r * cos(t), y = cy + r * sin(t))
}

basin_blob <- function(cx, cy, rx, ry, n = 501) {
  t <- seq(0, 2 * pi, length.out = n)
  data.frame(x = cx + rx * cos(t) * (1 + 0.055 * sin(3 * t)),
             y = cy + ry * sin(t) * (1 + 0.045 * cos(2 * t)))
}

base_theme <- function() {
  theme_void(base_family = "Georgia", base_size = 18) +
    theme(plot.title = element_text(family = "Georgia", face = "bold", size = 23,
                                    colour = ink, margin = margin(b = 5)),
          plot.subtitle = element_text(family = "Georgia", size = 15, colour = muted,
                                       margin = margin(b = 12)),
          plot.background = element_rect(fill = bg, colour = bg),
          panel.background = element_rect(fill = bg, colour = bg),
          plot.margin = margin(18, 24, 14, 24))
}

arrow_segment <- function(x, y, xend, yend, colour = ink, width = 1.05, arrow_len = 0.17) {
  annotate("segment", x = x, y = y, xend = xend, yend = yend,
           colour = colour, linewidth = width, lineend = "round",
           arrow = grid::arrow(length = unit(arrow_len, "inches"), type = "closed"))
}

math_label <- function(x, y, label, colour = ink, size = 5.1, hjust = 0.5, vjust = 0.5) {
  annotate("text", x = x, y = y, label = label, parse = TRUE, family = "Georgia",
           colour = colour, size = size, hjust = hjust, vjust = vjust)
}

plain_label <- function(x, y, label, colour = ink, size = 5.0, hjust = 0.5, vjust = 0.5) {
  annotate("text", x = x, y = y, label = label, parse = FALSE, family = "Georgia",
           colour = colour, size = size, hjust = hjust, vjust = vjust)
}

write_png <- function(plot, filename) {
  png(file.path(out_dir, filename), width = 2400, height = 1500, units = "px", res = 220,
      type = "cairo", family = "Georgia", bg = bg, pointsize = 18)
  print(plot)
  dev.off()
}

# 1. The punctured domain has an inner boundary whose outward normal points into
# the removed ball. At that sphere it is opposite the radial unit vector e_r.
cx <- 4.15
cy <- 3.30
eps <- 0.48
theta <- pi / 4
e <- c(cos(theta), sin(theta))
p <- c(cx, cy) + eps * e
blob <- basin_blob(cx, cy, rx = 3.0, ry = 2.28)
hole <- circle(cx, cy, eps)

fig1 <- ggplot() +
  geom_polygon(data = blob, aes(x, y), fill = basin_a, colour = NA) +
  geom_path(data = blob, aes(x, y), colour = blue, linewidth = 1.2) +
  geom_polygon(data = hole, aes(x, y), fill = bg, colour = orange,
               linewidth = 1.2, linetype = "22") +
  annotate("point", x = cx, y = cy, size = 3.3, colour = ink) +
  arrow_segment(p[1], p[2], p[1] - 0.30 * e[1], p[2] - 0.30 * e[2], colour = orange) +
  arrow_segment(p[1], p[2], p[1] + 0.88 * e[1], p[2] + 0.88 * e[2], colour = teal) +
  arrow_segment(7.10, 3.47, 8.00, 3.47, colour = blue) +
  math_label(2.05, 5.05, "Omega[A]", colour = blue, size = 6.0) +
  plain_label(2.05, 4.64, "surviving basin", colour = blue, size = 4.5) +
  math_label(4.46, 3.02, "bold(R)[A]", colour = ink, size = 4.1, hjust = 0) +
  math_label(5.34, 4.45, "hat(e)[r]", colour = teal, size = 4.9, hjust = 0) +
  math_label(3.40, 2.73, "bold(n)[inner]", colour = orange, size = 4.7, hjust = 1) +
  math_label(3.68, 1.80, "bold(n)[inner] == -hat(e)[r]", colour = ink, size = 5.0) +
  math_label(8.20, 3.52, "bold(n)[A]", colour = blue, size = 5.0, hjust = 0) +
  plain_label(8.20, 3.12, "outward from Ω_A", colour = muted, size = 4.1, hjust = 0) +
  math_label(5.26, 2.35, "B[epsilon](bold(R)[A])", colour = orange, size = 4.5, hjust = 0) +
  annotate("segment", x = 5.20, y = 2.49, xend = 4.53, yend = 3.01,
           colour = orange, linewidth = 0.75) +
  labs(title = "The puncture creates an inner boundary",
       subtitle = "Blue shading marks the basin with its nucleus-centred ball removed. Cross-section; not to scale.") +
  coord_fixed(xlim = c(0.8, 9.7), ylim = c(1.05, 5.82), expand = FALSE, clip = "off") +
  base_theme()
write_png(fig1, "punctured-basin-normals.png")

# 2. A shared IAS has one field value and two opposite outward normals, so its
# signed flux contributions cancel pairwise.
y_if <- seq(1.05, 5.85, length.out = 180)
x_if <- 5.08 + 0.12 * sin((y_if - 1.05) / 4.8 * pi)
interface <- data.frame(x = x_if, y = y_if)
hole_a <- circle(2.85, 3.55, 0.22)
hole_b <- circle(7.35, 3.55, 0.22)
left_basin <- data.frame(x = c(0.55, x_if, 0.55), y = c(1.05, y_if, 5.85))
right_basin <- data.frame(x = c(x_if, 9.5, 9.5),
                          y = c(y_if, 5.85, 1.05))

fig2 <- ggplot() +
  geom_polygon(data = left_basin, aes(x, y), fill = basin_a, colour = NA) +
  geom_polygon(data = right_basin, aes(x, y), fill = basin_b, colour = NA) +
  geom_polygon(data = hole_a, aes(x, y), fill = bg, colour = orange,
               linewidth = 0.95, linetype = "22") +
  geom_polygon(data = hole_b, aes(x, y), fill = bg, colour = orange,
               linewidth = 0.95, linetype = "22") +
  annotate("point", x = 2.85, y = 3.55, size = 2.2, colour = ink) +
  annotate("point", x = 7.35, y = 3.55, size = 2.2, colour = ink) +
  geom_path(data = interface, aes(x, y), colour = ink, linewidth = 1.4) +
  arrow_segment(4.08, 3.55, 6.30, 3.55, colour = red, width = 1.35, arrow_len = 0.20) +
  arrow_segment(5.15, 4.75, 6.30, 4.75, colour = blue, width = 1.15) +
  arrow_segment(5.12, 2.12, 3.96, 2.12, colour = blue, width = 1.15) +
  math_label(2.55, 4.35, "Omega[A]", colour = blue, size = 6.5) +
  math_label(7.75, 4.35, "Omega[B]", colour = "#8A6A3F", size = 6.5) +
  math_label(3.18, 3.31, "bold(R)[A]", colour = ink, size = 3.7, hjust = 0) +
  math_label(7.68, 3.31, "bold(R)[B]", colour = ink, size = 3.7, hjust = 0) +
  math_label(5.55, 5.45, "S[AB]", colour = ink, size = 5.0, hjust = 0) +
  math_label(6.47, 4.79, "bold(n)[A]", colour = blue, size = 4.8, hjust = 0) +
  math_label(3.80, 2.08, "bold(n)[B]", colour = blue, size = 4.8, hjust = 1) +
  math_label(6.44, 3.78, "bold(S)[IQA]", colour = red, size = 5.0, hjust = 0) +
  plain_label(5.25, 0.82, "At the shared point: one field, opposite outward normals",
              colour = muted, size = 4.4) +
  math_label(5.25, 0.48, "bold(n)[B] == -bold(n)[A]", colour = ink, size = 4.6) +
  math_label(5.25, 0.14, "Delta*V[surf](Omega[A]) + Delta*V[surf](Omega[B]) == 0",
             colour = ink, size = 4.2) +
  labs(title = "One shared IAS, two signed fluxes",
       subtitle = "The red field crosses the shared surface; both punctured basins use their own outward normal. Schematic.") +
  coord_fixed(xlim = c(0.35, 9.75), ylim = c(0.0, 6.05), expand = FALSE, clip = "off") +
  base_theme()
write_png(fig2, "shared-ias-opposite-flux.png")

# 3. A finite-radius sphere adds a computational cap to the boundary of
# Omega_A intersected with a ball; that cap is distinct from the genuine IAS.
cx3 <- 3.05
cy3 <- 3.00
R <- 2.42
x_interface <- 4.85
dy <- sqrt(R^2 - (x_interface - cx3)^2)
y_lo <- cy3 - dy
y_hi <- cy3 + dy
theta_top <- acos((x_interface - cx3) / R)
theta_left_arc <- seq(theta_top, 2 * pi - theta_top, length.out = 260)
cap_arc <- data.frame(x = cx3 + R * cos(theta_left_arc),
                      y = cy3 + R * sin(theta_left_arc))
ias_segment <- data.frame(x = rep(x_interface, 120), y = seq(y_lo, y_hi, length.out = 120))
cut_domain <- rbind(cap_arc, ias_segment)
cut_circle <- circle(cx3, cy3, R)
small_hole <- circle(cx3, cy3, 0.16)
cap_theta <- 220 * pi / 180
cap_point <- c(cx3 + R * cos(cap_theta), cy3 + R * sin(cap_theta))
radius_theta <- 135 * pi / 180
radius_point <- c(cx3 + R * cos(radius_theta), cy3 + R * sin(radius_theta))

fig3 <- ggplot() +
  annotate("rect", xmin = 0.45, xmax = x_interface, ymin = 0.45, ymax = 5.55,
           fill = basin_a, colour = NA) +
  annotate("rect", xmin = x_interface, xmax = 8.75, ymin = 0.45, ymax = 5.55,
           fill = basin_b, colour = NA) +
  geom_polygon(data = cut_domain, aes(x, y), fill = "#C7D9E7", colour = NA, alpha = 0.85) +
  geom_path(data = cut_circle, aes(x, y), colour = muted, linewidth = 0.9, linetype = "32") +
  geom_path(data = cap_arc, aes(x, y), colour = orange, linewidth = 1.55) +
  geom_path(data = data.frame(x = rep(x_interface, 120), y = seq(0.45, 5.55, length.out = 120)),
            aes(x, y),
            colour = ink, linewidth = 1.5) +
  geom_polygon(data = small_hole, aes(x, y), fill = bg, colour = orange,
               linewidth = 0.9, linetype = "22") +
  annotate("point", x = cx3, y = cy3, size = 2.5, colour = ink) +
  arrow_segment(cap_point[1], cap_point[2], cap_point[1] + 0.62 * cos(cap_theta),
                cap_point[2] + 0.62 * sin(cap_theta), colour = orange, width = 1.05) +
  arrow_segment(cx3, cy3, radius_point[1], radius_point[2], colour = muted, width = 0.85,
                arrow_len = 0.13) +
  arrow_segment(x_interface, 3.35, x_interface + 1.00, 3.35, colour = blue, width = 1.05) +
  math_label(0.62, 5.18, "partialdiff*B[R]~'∩'~Omega[A]", colour = orange, size = 4.1, hjust = 0) +
  plain_label(0.62, 4.82, "artificial cap", colour = orange, size = 4.0, hjust = 0) +
  math_label(1.55, 3.95, "Omega[A]", colour = blue, size = 5.4) +
  math_label(6.70, 4.88, "Omega[B]", colour = "#8A6A3F", size = 5.4) +
  math_label(5.08, 3.52, "S[AB]", colour = ink, size = 4.6, hjust = 0) +
  math_label(5.96, 3.40, "bold(n)[A]", colour = blue, size = 4.3, hjust = 0) +
  math_label(3.29, 2.83, "bold(R)[A]", colour = ink, size = 3.8, hjust = 0) +
  plain_label(2.32, 4.86, "R", colour = muted, size = 4.0) +
  plain_label(0.62, 0.83, "outward cap normal",
              colour = orange, size = 3.65, hjust = 0) +
  plain_label(4.55, 0.14, "The spherical cap closes a finite domain; it is not the IAS.",
              colour = muted, size = 3.9) +
  labs(title = "A truncation cap is not an atomic surface",
       subtitle = "The solid IAS divides the basins; the orange arc is an artificial radius-R cutoff. Schematic.") +
  coord_fixed(xlim = c(0.35, 8.90), ylim = c(0.00, 5.60), expand = FALSE, clip = "off") +
  base_theme()
write_png(fig3, "truncation-cap-vs-ias.png")

message("Wrote three PNG schematics to ", out_dir)
