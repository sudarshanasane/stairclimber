// Stair Climber site: theme toggle, mobile nav, scroll progress, active nav, gallery filter, lightbox, copy code.
(function () {
  "use strict";
  var root = document.documentElement;

  // ---- theme ----
  var themeButton = document.getElementById("theme-toggle");
  function syncThemeLabel() {
    var isLight = root.getAttribute("data-theme") === "light";
    themeButton.textContent = isLight ? "Dark" : "Light";
    themeButton.setAttribute("aria-label", isLight ? "Switch to dark theme" : "Switch to light theme");
  }
  themeButton.addEventListener("click", function () {
    var next = root.getAttribute("data-theme") === "light" ? "dark" : "light";
    root.setAttribute("data-theme", next);
    try { localStorage.setItem("stairclimber-theme", next); } catch (e) {}
    syncThemeLabel();
  });
  syncThemeLabel();

  // ---- mobile menu ----
  var menuButton = document.getElementById("menu-toggle");
  var nav = document.getElementById("main-nav");
  menuButton.addEventListener("click", function () {
    var open = nav.classList.toggle("is-open");
    menuButton.setAttribute("aria-expanded", String(open));
  });
  nav.addEventListener("click", function (event) {
    if (event.target.tagName === "A") {
      nav.classList.remove("is-open");
      menuButton.setAttribute("aria-expanded", "false");
    }
  });

  // ---- scroll progress + active section ----
  var bar = document.getElementById("scroll-progress-bar");
  var navLinks = Array.prototype.slice.call(nav.querySelectorAll("a"));
  var sections = navLinks.map(function (link) {
    return document.querySelector(link.getAttribute("href"));
  });
  function onScroll() {
    var max = document.documentElement.scrollHeight - window.innerHeight;
    bar.style.transform = "scaleX(" + (max > 0 ? window.scrollY / max : 0) + ")";
    var current = -1;
    sections.forEach(function (section, index) {
      if (section && section.getBoundingClientRect().top < window.innerHeight * 0.35) {
        current = index;
      }
    });
    navLinks.forEach(function (link, index) {
      link.classList.toggle("is-active", index === current);
    });
  }
  window.addEventListener("scroll", onScroll, { passive: true });
  onScroll();

  // ---- gallery filter ----
  var filters = document.querySelectorAll(".gallery-filter");
  var items = document.querySelectorAll(".gallery-item");
  filters.forEach(function (button) {
    button.addEventListener("click", function () {
      var category = button.getAttribute("data-filter");
      filters.forEach(function (other) {
        var active = other === button;
        other.classList.toggle("is-active", active);
        other.setAttribute("aria-pressed", String(active));
      });
      items.forEach(function (item) {
        item.hidden = category !== "all" && item.getAttribute("data-category") !== category;
      });
    });
  });

  // ---- lightbox ----
  var dialog = document.getElementById("photo-dialog");
  var dialogImage = document.getElementById("dialog-image");
  var dialogCaption = document.getElementById("dialog-caption");
  var dialogTitle = document.getElementById("dialog-title");
  document.querySelectorAll("[data-full]").forEach(function (button) {
    button.addEventListener("click", function () {
      var caption = button.getAttribute("data-caption") || "";
      dialogImage.src = button.getAttribute("data-full");
      dialogImage.alt = caption;
      dialogCaption.textContent = caption;
      dialogTitle.textContent = caption.split(/[—.:]/)[0];
      if (typeof dialog.showModal === "function") {
        dialog.showModal();
      } else {
        window.open(button.getAttribute("data-full"), "_blank");
      }
    });
  });
  document.getElementById("dialog-close").addEventListener("click", function () {
    dialog.close();
  });
  dialog.addEventListener("click", function (event) {
    if (event.target === dialog) {
      dialog.close();
    }
  });

  // ---- copy code ----
  document.querySelectorAll("[data-copy-target]").forEach(function (button) {
    button.addEventListener("click", function () {
      var source = document.getElementById(button.getAttribute("data-copy-target"));
      navigator.clipboard.writeText(source.textContent).then(function () {
        button.textContent = "Copied";
        setTimeout(function () { button.textContent = "Copy"; }, 1500);
      });
    });
  });
})();
