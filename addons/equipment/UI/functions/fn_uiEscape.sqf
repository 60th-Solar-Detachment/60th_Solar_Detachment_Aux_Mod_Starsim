/*
 * Escapes player text (names, callsigns, item names) so structured text doesn't read it as markup.
 *
 * Arguments:
 * Text <STRING>
 *
 * Return Value:
 * Escaped text <STRING>
 */
((_this regexReplace ["&", "&amp;"]) regexReplace ["<", "&lt;"]) regexReplace [">", "&gt;"]
